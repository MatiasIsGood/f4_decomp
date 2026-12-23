// src/f4staging/f4blk_140fe0000_5_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140fe5d50
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140fe5d50 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;
class BSLight;
class Projectile;
class TESIdleForm;
class TESObjectREFR;
class VATSCameraContext;
class VATSCommand;
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;

// src: modding community, intrusive pointer policies
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (object)
            object->DecRefCount();
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

    __forceinline ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* pointer;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw() { if (pointer) pointer->DecRefCount(); }

    T* pointer;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 ActionPoints::Action
namespace ActionPoints
{
    enum Action
    {
        kReload = 5,
        kReloadAlternate = 11
    };
}

// src: PC_PDB_2019 HitData methods and VATS command link
class HitData
{
public:
    ~HitData() throw(); // Q14: Original has no unwind cleanup for the command release.
    void ClearVATSCommand();

    float hitPositionX;
    float hitPositionY;
    float hitPositionZ;
    float hitDirectionX;
    float hitDirectionY;
    float hitDirectionZ;
    uint32_t aggressor;
    uint32_t target;
    uint32_t source;
    const void* weapon;
    const void* weaponInstance;
    const void* criticalEffect;
    const void* damageTypes;
    const void* attackData;
    const void* hitMaterial;
    float healthDamage;
    float totalDamage;
    float physicalDamage;
    float stagger;
    float sneakAttackMultiplier;
    float bonusHealthDamageMultiplier;
    uint32_t flags;
    float reflectedDamage;
    VATSCommandPtr vatsCommand;
    const void* unk80;
    const void* unk88;
    const void* unk90;
    const void* unk98;
    const void* unkA0;
    const void* unkA8;
    const void* unkB0;
    const void* unkB8;
    const void* unkC0;
    const void* unkC8;
    const void* unkD0;
    const void* unkD8;
};

static_assert(offsetof(HitData, vatsCommand) == 0x78, "HitData::vatsCommand offset");
static_assert(sizeof(HitData) == 0xE0, "HitData size");

// src: PC_PDB_2019 VATSCommand; fields verified from VATSCommand::VATSCommand and SetupReloadCommand
class VATSCommand
{
public:
    ~VATSCommand() throw() {}
    __forceinline void DecRefCount()
    {
        if (refCount == 2 && hitData.vatsCommand.pointer == this)
            hitData.ClearVATSCommand();
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~VATSCommand();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long refCount;
    ActionPoints::Action actionType;
    ObjectRefHandle targetHandle;
    int32_t bodyPartIndex;
    NiPointer<NiRefObject> targetNode;
    const void* unk18;
    HitData hitData;
    const void* unk100;
    float actionPointsCost;
    float unk10C;
    const void* unk110;
    float damageMultiplier;
    float unk11C;
    uint8_t attackCount;
};

static_assert(offsetof(VATSCommand, actionType) == 0x04, "VATSCommand::actionType offset");
static_assert(offsetof(VATSCommand, targetHandle) == 0x08, "VATSCommand::targetHandle offset");
static_assert(offsetof(VATSCommand, targetNode) == 0x10, "VATSCommand::targetNode offset");
static_assert(offsetof(VATSCommand, hitData) == 0x20, "VATSCommand::hitData offset");
static_assert(offsetof(VATSCommand, attackCount) == 0x120, "VATSCommand::attackCount offset");

// src: PC_PDB_2019 ActionPoints::IsMeleeAttackAction (0x140699520)
extern "C" bool FUN_140699520(ActionPoints::Action actionType);

namespace VATSUtils
{
    // src: PC_PDB_2019 0x140fe85b0
    void StopCommandAction(const VATSCommand& command, Actor& attacker);
}

// src: reasoned name for the stateless command removal predicate (lambda in VATS::FreeHeadAction)
struct InvalidCommandPredicate
{
    bool operator()(const VATSCommandPtr& command) const
    {
        return command.pointer == nullptr;
    }
};

// src: PC_PDB_2019 BSTArrayIterator
template <class T>
struct BSTArrayIterator
{
    T* pointer;

    T& operator*() const { return *pointer; }
    T* operator->() const { return pointer; }
    bool operator==(const BSTArrayIterator& other) const { return pointer == other.pointer; }
    bool operator!=(const BSTArrayIterator& other) const { return pointer != other.pointer; }
    BSTArrayIterator& operator--()
    {
        --pointer;
        return *this;
    }
};

// src: PC_PDB_2019 BSTArray members and layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    bool empty() const { return size == 0; }
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    Iterator rbegin()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() + (size - 1);
        return it;
    }

    Iterator rend()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() - 1;
        return it;
    }

    void Remove(uint32_t index, uint32_t count);

    __forceinline void RemoveRange(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (GetData()) {
                DestructItems(0, size);
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i)
                GetData()[index + i].~T();
            MoveItems(GetData(), index, index + count, size - (index + count), sizeof(T));
            size -= count;
        }
    }

    __forceinline Iterator RRemoveAt(Iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.pointer - GetData());
        Remove(index, 1);
        Iterator result;
        result.pointer = empty() ? nullptr : GetData() + (index - 1);
        return result;
    }

    // Q14: Stand-in body for BSTArray::ConditionalRemove<lambda> (0x140fe9d40), a header
    // template defined in VATS.cpp whose body the compiler inspects to see the empty
    // predicate is untouched, keeping the second home slot free for saved registers.
    void FUN_140fe9d40(const InvalidCommandPredicate& predicate, bool fastRemove)
    {
        T* it = empty() ? nullptr : GetData();
        while (it != (empty() ? nullptr : GetData() + size)) {
            if (predicate(*it)) {
                uint32_t idx = static_cast<uint32_t>(it - GetData());
                if (fastRemove) {
                    Remove(idx, 1);
                    Remove(idx, 1);
                } else {
                    RemoveRange(idx, 1);
                }
                it = empty() ? nullptr : GetData() + idx;
            } else {
                ++it;
            }
        }
    }

private:
    friend class VATS;

    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<VATSCommandPtr, BSTArrayHeapAllocator> VATSCommandArray;

// src: PC_PDB_2019 VATS layout
class VATS :
    public BSTEventSink<WeaponFiredEvent>,
    public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
protected:
    void FreeHeadAction();

    enum VATS_MODE_ENUM : uint32_t;
    VATSCommandArray CommandsA;
    VATS_MODE_ENUM eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    NiPointer<BSLight> spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
    NiPointer<Actor> spStranger;
    NiPointer<Projectile> spPredictionProjectile;
    VATSCommandPtr spReloadCommand;
    VATSCommandPtr spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
    bool bProjectileNearTarget;
    bool bApplyCritical;
    bool bFirstAttackExecuted;
    bool bFirstAttackFired;
    bool bReadyForShutdown;
    bool bWantsStranger;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x140fe5d50
void VATS::FreeHeadAction()
{
    if (!CommandsA.empty()) {
        if (spVATSAttacker.pointer && FUN_140699520(CommandsA[0]->actionType)) {
            const VATSCommand& command = *CommandsA[0];
            if (command.attackCount > 0)
                VATSUtils::StopCommandAction(command, *spVATSAttacker.pointer);
        }

        CommandsA.RemoveRange(0, 1);

        const InvalidCommandPredicate predicate;
        CommandsA.FUN_140fe9d40(predicate, false);

        ObjectRefHandle lastTargetHandle;
        VATSCommandArray::Iterator command = CommandsA.rbegin();
        while (command != CommandsA.rend()) {
            if ((*command)->actionType == ActionPoints::kReload ||
                (*command)->actionType == ActionPoints::kReloadAlternate) {
                if (command == CommandsA.rbegin()) {
                    command = CommandsA.RRemoveAt(command);
                    continue;
                }
                (*command)->targetHandle = lastTargetHandle;
            } else {
                lastTargetHandle = (*command)->targetHandle;
            }
            --command;
        }

        fVATSCommandTimer = 0.0f;
    }
}
}   // namespace f4m_140fe5d50
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
