// src/f4staging/f4blk_140fe0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140fe85b0
namespace f4m_140fe85b0 {
class TESForm;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;  // +08
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
        uint64_t uiUnknown20;
        uint64_t uiUnknown28;
        uint64_t uiUnknown30;
        uint64_t uiUnknown38;
        uint64_t uiUnknown40;
        uint64_t uiUnknown48;
        uint64_t uiUnknown50;
        uint64_t uiUnknown58;
        uint64_t uiUnknown60;
        uint64_t uiUnknown68;
        uint64_t uiUnknown70;
        uint64_t uiUnknown78;
        uint64_t uiUnknown80;
        uint64_t uiUnknown88;
        uint64_t uiUnknown90;
        uint64_t uiUnknown98;
        uint64_t uiUnknownA0;
        uint64_t uiUnknownA8;
        uint64_t uiUnknownB0;
        uint64_t uiUnknownB8;
        uint64_t uiUnknownC0;
        uint64_t uiUnknownC8;
        uint64_t uiUnknownD0;
        uint64_t uiUnknownD8;
        uint64_t uiUnknownE0;
        uint64_t uiUnknownE8;
        uint64_t uiUnknownF0;
        uint64_t uiUnknownF8;
        uint64_t uiUnknown100;
        uint64_t uiUnknown108;
        uint32_t uiFlags;  // +110, weapon flags
    };

    // fields +00..+197: meaning unknown
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
    uint64_t uiUnknownE0;
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    uint64_t uiUnknown120;
    uint64_t uiUnknown128;
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    uint64_t uiUnknown170;
    uint64_t uiUnknown178;
    uint64_t uiUnknown180;
    uint64_t uiUnknown188;
    uint64_t uiUnknown190;
    InstanceData weaponData;  // +198, the base form's own weapon data (inferred: +198 + 110 = +2A8)
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class NiAVObject;

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;  // +00
};

// Only the size matters here.
struct HitData
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    unsigned int eAction;                 // +004 ActionPoints::Action
    unsigned int hTarget;                 // +008 BSPointerHandle<TESObjectREFR>
    unsigned int eLimb;                   // +00C BGSBodyPartDefs::LIMB_ENUM
    NiAVObject* spAimAtObj;               // +010 NiPointer<NiAVObject>
    uint64_t uiUnknown18;                 // +018 padding before hitData
    HitData hitData;                      // +020
    class SpellItem* pMeleeImpactEffect;  // +100
    float fActionPointCost;               // +108
    float fMinActionTime;                 // +10C
    float fActionExecuteDelay;            // +110
    float fFakeShotFrequency;             // +114
    float fDamageMult;                    // +118
    unsigned int uiLoadedAmmoCount;       // +11C
    unsigned char ucFireShots;            // +120
    bool bStranger : 1;                   // +121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                  // +122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
};

namespace VATSUtils
{
    void StopCommandAction(const VATSCommand& arCommand, Actor& arActor);
}

// src: PC_PDB_2019 0x140fe85b0
void VATSUtils::StopCommandAction(const VATSCommand& arCommand, Actor& arActor)
{
    if (!arCommand.bActionExecuteSuccess)
        return;

    BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)));
    if (kWeapon.pObject) {
        bool bInterrupt = kWeapon.spInstanceData
            ? ((static_cast<const TESObjectWEAP::InstanceData*>(kWeapon.spInstanceData)->uiFlags & 0x8000) != 0)
            : ((kWeapon.GetObject()->weaponData.uiFlags & 0x8000) != 0);
        if (bInterrupt)
            arActor.InterruptAttack();
    }
}
}   // namespace f4m_140fe85b0

// @f4 0x140fe8750
namespace f4m_140fe8750 {
class HandleManager;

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
    // The copy constructor is written out, so a handle passed by value goes through a copy on the stack.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor, a TESObjectREFR; form type 0x41)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    // src: reasoned name (the heap, set up on first use)
    static MemoryManager& GetHeap();
};

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up

inline MemoryManager& MemoryManager::GetHeap()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the size taken from the layout of VATSCommand)
// src: reasoned layout (16-byte aligned, as its offset in VATSCommand shows; the members are not used here and
// stand as 8-byte words)
class __declspec(align(16)) HitData
{
public:
    uint64_t unk00;       // 00
    uint64_t unk08;       // 08
    uint64_t unk10;       // 10
    uint64_t unk18;       // 18
    uint64_t unk20;       // 20
    uint64_t unk28;       // 28
    uint64_t unk30;       // 30
    uint64_t unk38;       // 38
    uint64_t unk40;       // 40
    uint64_t unk48;       // 48
    uint64_t unk50;       // 50
    uint64_t unk58;       // 58
    uint64_t unk60;       // 60
    uint64_t unk68;       // 68
    uint64_t unk70;       // 70
    uint64_t unk78;       // 78
    uint64_t unk80;       // 80
    uint64_t unk88;       // 88
    uint64_t unk90;       // 90
    uint64_t unk98;       // 98
    uint64_t unka0;       // a0
    uint64_t unka8;       // a8
    uint64_t unkb0;       // b0
    uint64_t unkb8;       // b8
    uint64_t unkc0;       // c0
    uint64_t unkc8;       // c8
    uint64_t unkd0;       // d0
    uint64_t unkd8;       // d8
};

// src: PC_PDB_2019 (ActionPoints::Action)
namespace ActionPoints
{
    enum Action
    {
        // src: reasoned name (the action a playback of an impact uses)
        kAction12 = 12
    };
}

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

class NiAVObject;
class SpellItem;

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00; 0x130 bytes)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 0x140fdf800
    VATSCommand();

    // Commands are allocated from the game heap.
    void* operator new(size_t aSize) { return MemoryManager::GetHeap().Allocate(aSize, 0, false); }
    void operator delete(void* apMemory);

    ActionPoints::Action eAction;             // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
    NiAVObject* spAimAtObj;                   // 10  NiPointer<NiAVObject>
    HitData hitData;                          // 20
    SpellItem* pMeleeImpactEffect;            // 100
    float fActionPointCost;                   // 108
    float fMinActionTime;                     // 10c
    float fActionExecuteDelay;                // 110
    float fFakeShotFrequency;                 // 114
    float fDamageMult;                        // 118
    unsigned int uiLoadedAmmoCount;           // 11c
    unsigned char ucFireShots;                // 120
    bool bStranger : 1;                       // 121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                      // 122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand is 0x130 bytes");

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<VATSCommand>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // src: PC_PDB_2019 0x1402bfcd0
    static void Release(T* apPtr);
};

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }

    T* pPtr;   // 00

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    // src: PC_PDB_2019 0x140fdfef0
    static void InitializeCommand(VATSCommand& arCommand, BSPointerHandle<TESObjectREFR> ahTarget,
        ActionPoints::Action aeAction);
    // src: PC_PDB_2019 0x140fe1d30
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce);
};

// src: PC_PDB_2019 (Projectile::ImpactData)
// src: reasoned layout (the hit point and normal, the collision object, the handle of the reference hit at 20)
class Projectile
{
public:
    struct ImpactData
    {
        float fLocationX;                             // 00
        float fLocationY;                             // 04
        float fLocationZ;                             // 08
        float fNormalX;                               // 0c
        float fNormalY;                               // 10
        float fNormalZ;                               // 14
        void* pCollisionObject;                       // 18
        BSPointerHandle<TESObjectREFR> hCollidee;     // 20
    };
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/VATS.cpp; it captures the VATS object)
struct lambda_bea43af5cffa8f74d423a1e8cbae9f91
{
    BSContainer::ForEachResult operator()(const Projectile::ImpactData& arImpact) const;

    VATS* pVATS;   // 00
};

// src: reasoned name (the reference as an actor, or null when it is not an actor reference)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x140fe8750
// Plays back in VATS the first impact that hit an actor; the walk over the impacts stops there.
BSContainer::ForEachResult lambda_bea43af5cffa8f74d423a1e8cbae9f91::operator()(const Projectile::ImpactData& arImpact) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    // Look up the reference the impact hit.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one owning holder handed
    // straight to the lookup re-reads the pointer from the stack and tests it again before the release.
    BSScopedHandleRef<TESObjectREFR> spimpactRef(LookupRefByHandle(arImpact.hCollidee));
    if (spimpactRef) {
        // Q14: the actor test goes through an inline helper; written in place (conditional or if) the compiler
        // folds it into the null test and drops the separate test of the cast pointer.
        if (AsActor(spimpactRef)) {
            // Build a command aimed at the reference and play it back.
            BSTSmartPointer<VATSCommand> spCommand(new VATSCommand);
            VATS::InitializeCommand(*spCommand, arImpact.hCollidee, ActionPoints::kAction12);
            pVATS->DoVATSPlayback(*spCommand, false);
            eResult = BSContainer::kStop;
        }
    }
    return eResult;
}
}   // namespace f4m_140fe8750

// @f4 0x140fe8870
namespace f4m_140fe8870 {
// FUN_140fe8870 (Game/AI/Combat/VATS.cpp): a lambda handed to a ConditionalRemove over the queued VATS commands.
// A melee command is dropped when its target is gone or dead, or, for commands flagged that way, when the target
// still has more health than the threshold at DAT_143726c48. Other commands are kept.

// src: PC_PDB_2019 (NiRefObject, reduced: the vtable slot 1 deleter and the count)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: RTTI (BSHandleRefObject: the low 10 bits of the count are references, the rest handle bits)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced: virtual slots 0-191 only keep the slot numbers)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    char m_pad08[0x20 - 0x08];
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject, ...)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual bool IsDead(bool abNotEssential) const;   // slot 192, src: vtable + shared symbol map

    float GetHealth() const;
};

// src: PC_PDB_2019 (NiPointer<T> over a BSHandleRefObject count)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle<T, Handle>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer, with its NiPointer out-param seen as the raw
// pointer it holds (a reference the caller then owns).
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR>& ahHandle, TESObjectREFR*& arpObject);

// The reference a handle points to, or none.
inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& ahHandle)
{
    TESObjectREFR* pObject = 0;
    FUN_14000ab60(ahHandle, pObject);
    return NiPointer<TESObjectREFR>(pObject, NiPointer<TESObjectREFR>::Adopt());
}

// src: PC_PDB_2019 (ActionPoints::IsMeleeAttackAction, not bound yet)
bool FUN_140699520(unsigned int aeAction);

extern int DAT_143726c48;   // health threshold for flagged melee commands

// Whether the target still has more health than the threshold.
inline bool IsAboveHealthThreshold(const TESObjectREFR* apTarget)
{
    int iThreshold = DAT_143726c48;
    return apTarget->GetHealth() > (float)iThreshold;
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (VATS command, reduced)
struct VATSCommand
{
    unsigned int uiRefCount;                 // 00
    unsigned int eAction;                    // 04
    BSPointerHandle<TESObjectREFR> hTarget;  // 08
    char m_pad0c[0x121 - 0x0c];
    unsigned char ucFlags;                   // 121
};

// The lambda's closure (captures nothing used here).
struct RemoveInvalidMeleeCommands
{
    BSContainer::ForEachResult FUN_140fe8870(VATSCommand*& arpCommand, bool& abRemove) const throw();
};

BSContainer::ForEachResult RemoveInvalidMeleeCommands::FUN_140fe8870(VATSCommand*& arpCommand, bool& abRemove) const throw()
{
    if (FUN_140699520(arpCommand->eAction))
    {
        NiPointer<TESObjectREFR> spTarget(GetSmartPointer(arpCommand->hTarget));
        abRemove = !spTarget || spTarget->IsDead(false) ||
                   ((arpCommand->ucFlags & 1) && IsAboveHealthThreshold(spTarget));
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140fe8870

// @f4 0x140fe8f10
namespace f4m_140fe8f10 {
// Only the bases and fields this function uses are modelled.

// src: PC_PDB_2019 (class NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// The low 10 bits of the count are the reference count; the rest are handle bits.  src: PC_PDB_2019 (class key)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if ((newRefCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = pObject;
            pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class BSIntrusiveRefCounted {
public:
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (class key)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void IncRefCount();
};

class ProjectileLaunchData;

// src: PC_PDB_2019 (class key)
class Projectile : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140fcada0
    static bool SetOriginAndDirection(ProjectileLaunchData& launchData);
};

// src: PC_PDB_2019 (class key)
class TESAmmo;

// src: PC_PDB_2019 (class key)
class TESObjectWEAP : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint32_t unk2C8;
    uint16_t unk2CC;
    uint8_t unk2CE;
    uint8_t weaponType;  // 2CF  src: reasoned name (7 to 9 are the ranged types)
};

// src: PC_PDB_2019 (class key)
class BGSProjectile {
public:
    // src: PC_PDB_2019 (enum name); values: src: reasoned name
    enum BGSProjectileFlags {
        kTypeBeam = 0x40000,
        kTypeArrow = 0x400000,
        kTypeMask = 0x7F0000
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t flags;  // C0  src: reasoned name
};

// src: PC_PDB_2019 (class key)
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& other);

    TESForm* object;                                // 00
    BSTSmartPointer<TBO_InstanceData> instanceData;  // 08
};

// src: PC_PDB_2019 (class key)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// src: PC_PDB_2019 (class key)
class BGSEquipIndex {
public:
    uint32_t index;
};

// src: PC_PDB_2019 (class key)
class ProjectileLaunchData {
public:
    ProjectileLaunchData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BGSProjectile* projectileBase;   // 18  src: reasoned name
    TESObjectREFR* shooter;          // 20  src: reasoned name
    uint64_t unk28;
    BGSObjectInstance fromWeapon;    // 30  src: reasoned name
    TESAmmo* fromAmmo;               // 40  src: reasoned name
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint16_t unk94;
    bool unk96;
    uint8_t unk97;
    uint64_t unk98;
};

// src: PC_PDB_2019 (class key)
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex equipIndex) const;
    // src: PC_PDB_2019 0x140db4ea0
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: PC_PDB_2019 (class key)
class PlayerCharacter : public Actor {
};

// src: PC_PDB_2019 0x14034c870
void* ResolveOverrideWithFallbacks(const void* form, const void* fallback, const void* instanceData);

extern PlayerCharacter* DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;

namespace VATSUtils {

// src: PC_PDB_2019 0x140fe8990
void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags type, ProjectileLaunchData& launchData, NiPointer<Projectile>& projectile);

// src: PC_PDB_2019 0x140fe8f10
void CreateAttackPredictionProjectile(NiPointer<Projectile>& projectile)
{
    projectile = 0;

    TESAmmo* ammo = 0;
    BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
    if (weapon.object) {
        TESObjectWEAP* weaponForm = static_cast<TESObjectWEAP*>(weapon.object);
        if (weaponForm->weaponType >= 7 && weaponForm->weaponType <= 9) {
            ammo = DAT_145aa4388->GetCurrentAmmo(DAT_1458e2998);
        }
    }
    if (weapon.object) {
        BGSProjectile* projectileBase = static_cast<BGSProjectile*>(ResolveOverrideWithFallbacks(weapon.object, ammo, weapon.instanceData.pObject));
        if (projectileBase) {
            BGSProjectile::BGSProjectileFlags type = static_cast<BGSProjectile::BGSProjectileFlags>(projectileBase->flags & BGSProjectile::kTypeMask);
            if (type == BGSProjectile::kTypeArrow || type == BGSProjectile::kTypeBeam) {
                ProjectileLaunchData launchData;
                launchData.shooter = DAT_145aa4388;
                launchData.projectileBase = projectileBase;
                launchData.unk96 = true;
                launchData.fromWeapon = weapon;
                launchData.fromAmmo = ammo;
                Projectile::SetOriginAndDirection(launchData);
                CreatePredictionProjectile(type, launchData, projectile);
            }
        }
    }
}

}  // namespace VATSUtils
}   // namespace f4m_140fe8f10
