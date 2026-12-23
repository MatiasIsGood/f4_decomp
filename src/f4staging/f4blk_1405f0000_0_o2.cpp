// src/f4staging/f4blk_1405f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1405f00c0
namespace f4m_1405f00c0 {
struct Actor;

struct MovementData {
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
    uint32_t unk60;
    uint8_t unk64;

    MovementData* FUN_14072a720();
    void FUN_14072a820(void* source);
};

struct Actor {
    uint32_t GetMovementState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x30); }
    void FUN_1405fb0b0(void* source, MovementData& data, uint8_t flag);
};

struct ActorList : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_1405ebeb0(Actor* const& actor);
    void FUN_140578ea0(Actor* const& actor);
    void FUN_140579990(int index, uint32_t count);
};

struct ActorUpdater {
    ActorList* actors;
    void* source;
    uint8_t* target;
    uint8_t flag;

    bool UpdateMovement(Actor* subject, MovementData& data)
    {
        subject->FUN_1405fb0b0(source, data, flag);
        return subject->GetMovementState() != 0;
    }
    int FUN_1405f00c0(Actor* actor);
};

// Updates the actor from the source; actors left behind are dropped from the list, active ones are added to it.
int ActorUpdater::FUN_1405f00c0(Actor* actor)
{
    Actor* subject = actor;
    if (subject && target) {
        MovementData data;
        data.FUN_14072a720();
        data.FUN_14072a820(source);
        if (target[0x1f] == 1 && UpdateMovement(subject, data)) {
            ActorList* list = actors;
            if (!list->FUN_1405ebeb0(actor)) {
                list->FUN_140578ea0(actor);
            }
        } else {
            ActorList* list = actors;
            int index = -1;
            for (int i = 0; static_cast<uint32_t>(i) < list->size && index == -1; ++i) {
                if (static_cast<Actor**>(list->data)[i] == subject) {
                    index = i;
                }
            }
            if (index != -1) {
                list->FUN_140579990(index, 1);
            }
        }
    }
    return target != 0;
}
}   // namespace f4m_1405f00c0

// @f4 0x1405f01c0
namespace f4m_1405f01c0 {
struct AIProcess;
struct BGSScene;

// src: modding community (handle reference count and deletion slot)
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    enum { kRefCountMask = 0x3FF };
    long refCount;
};

// src: reasoned layout from the reference-count and process accesses
struct Actor {
    uint64_t : 64, : 64, : 64, : 64;
    BSHandleRefObject handleRefObject;

    // The intervening actor members are opaque in this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;

    AIProcess* currentProcess;
};

// src: modding community (intrusive ownership for reference objects)
template <class T>
struct NiPointer {
    T* pointer;

    explicit NiPointer(T* adopted) : pointer(adopted) {}
    ~NiPointer()
    {
        if (pointer) {
            BSHandleRefObject& reference = pointer->handleRefObject;
            const long count = _InterlockedExchangeAdd(&reference.refCount, -1) - 1;
            if ((count & BSHandleRefObject::kRefCountMask) == 0) {
                reference.DeleteThis();
            }
        }
    }
};

// src: reasoned layout of the process record consulted by the scene check
struct ProcessSceneState {
    uint64_t : 64, : 64, : 64;
    const void* activePackage;
    uint64_t : 64;
    const BGSScene* scene;
};

// src: reasoned name for the expected scene and cached check result
struct SceneActorCheck {
    const BGSScene* scene;
    uint8_t result;

    int FUN_1405f01c0(const uint32_t* handle);
};

extern "C" bool FUN_140023740(const uint32_t* handle, Actor** actor);
extern "C" ProcessSceneState* FUN_140e3ab30(AIProcess* process);

// src: reasoned identity check against the actor's current scene
int SceneActorCheck::FUN_1405f01c0(const uint32_t* handle)
{
    Actor* resolvedActor = nullptr;
    FUN_140023740(handle, &resolvedActor);
    const NiPointer<Actor> reference(resolvedActor);
    Actor* const actor = reference.pointer;
    if (actor) {
        AIProcess* process = actor->currentProcess;
        ProcessSceneState* state;
        result = process && (state = FUN_140e3ab30(process)) && state->activePackage
                && state->scene == scene
            ? 0
            : 1;
    }

    return result != 0;
}
}   // namespace f4m_1405f01c0

// @f4 0x1405f02a0
namespace f4m_1405f02a0 {
// A reference as this visitor reads it: flags at +0x10 and its id at +0x14.
struct F02A0Ref {
    char unk00[0x10];    // 00
    uint32_t flags;      // 10 (bit 5: deleted)
    uint32_t id;         // 14
};

// The visitor's state.
struct F02A0Visitor {
    void* unk00;                 // 00
    F02A0Ref* current;           // 08
    char unk10[0x60];            // 10
    void* collector;             // 70
    void* stopCondition;         // 78
    void* filter;                // 80
    F02A0Ref* awaited;           // 88
    uint32_t foundId;            // 90
    bool option1;                // 94
    bool option2;                // 95
    bool option3;                // 96
    bool option4;                // 97
    bool awaitedSeen;            // 98
};

extern F02A0Ref* DAT_145aa4388;  // the player

bool FUN_14072afe0(void* filter, F02A0Ref** ref);                                       // whether the filter accepts
bool FUN_1405dbc10(F02A0Ref* ref, bool option1, bool option2, bool option3, bool option4);  // whether the ref qualifies
void* FUN_140411410(F02A0Ref* ref, void* handle);                                       // the ref's handle
void FUN_1400d8290(void* collector, void* handle);                                      // collects a handle
bool FUN_1405f28a0(void* condition, uint32_t unk);                                      // whether to stop

inline bool F02A0Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (a reference visitor; the real name is not known yet).
// While waiting for a reference, only notes when it comes by. Otherwise collects every qualifying reference (not
// the player, not deleted, accepted by the filter) and stops at the first one that meets the stop condition,
// keeping its id. Returns 1 to continue, 0 to stop.
uint32_t FUN_1405f02a0(F02A0Visitor* visitor, F02A0Ref* ref)
{
    uint32_t result = 1;
    if (visitor->awaited) {
        if (ref == visitor->awaited) {
            visitor->foundId = 0;
            visitor->awaited = NULL;
            visitor->awaitedSeen = true;
        }
    } else if (ref && ref != DAT_145aa4388 && !F02A0Bit(ref->flags, 5)) {
        visitor->current = ref;
        if (!visitor->filter || FUN_14072afe0(visitor->filter, &visitor->current)) {
            if (FUN_1405dbc10(ref, visitor->option1, visitor->option2, visitor->option3, visitor->option4)) {
                void* handle;
                FUN_1400d8290(visitor->collector, FUN_140411410(ref, &handle));
            }
        }
        if (visitor->stopCondition && FUN_1405f28a0(visitor->stopCondition, 5)) {
            visitor->foundId = ref->id;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1405f02a0

// @f4 0x1405f0440
namespace f4m_1405f0440 {
void FUN_1405f02a0(void*, void*, void*);

void FUN_1405f0440(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405f02a0(apArg1, apArg3, apArg3);
}
}   // namespace f4m_1405f0440

// @f4 0x1405f0450
namespace f4m_1405f0450 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm: iFormFlags at 0x10, bit 5 = deleted)
class TESForm
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    char cData00[0x10];
    uint32_t iFormFlags;   // 0x10
};

struct UniqueNPCData
{
    char cData[0x18];
};

// src: PC_PDB_2019 (BGSLocation: its unique NPCs at 0x98)
class BGSLocation : public TESForm
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEachUniqueNPC(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        const uint32_t uiCount = uiUniqueNPCCount;
        for (uint32_t i = 0; i < uiCount && eResult == BSContainer::FOR_EACH_CONTINUE; ++i)
        {
            const UniqueNPCData* const pData = pUniqueNPCs;
            eResult = arVisitor(pData[i]);
        }
        return eResult;
    }

    char cData14[0x98 - 0x14];
    UniqueNPCData* pUniqueNPCs;     // 0x98
    uint32_t uiUniqueNPCCapacity;   // 0xa0
    uint32_t uiPadA4;
    uint32_t uiUniqueNPCCount;      // 0xa8
};

class BGSRefAlias;
class TESQuest;
class BSTArrayHeapAllocator;

// src: PC_PDB_2019 (BSTArray: data, capacity, size)
template <class T, class Allocator>
class BSTArray
{
public:
    T* pData;              // 0x00
    uint32_t uiCapacity;   // 0x08
    uint32_t uiPad0c;
    uint32_t uiSize;       // 0x10
    uint32_t uiPad14;
};

// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer() throw();
};

// A time budget: the tick it started at and how many ticks it may run.
struct TimeBudget
{
    __int64 iStart;   // 0x00
    __int64 iLimit;   // 0x08
};

namespace
{
    struct UNLOADED_NPC_DATA;

    // The search for unloaded references: its results, and the location to resume from when it ran out of time.
    struct UnloadedRefSearch
    {
        char cData00[0xb8];
        BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> kResults;   // 0xb8
        BGSLocation* pResumeLocation;                                  // 0xd0
    };

    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        FindUnloadedUniqueNPCRefsForAliasVisitor(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>* apResults, BGSRefAlias* apAlias,
            BGSLocation* apLocation, const TESQuest* apQuest) throw();
        BSContainer::ForEachResult operator()(const UniqueNPCData& arData) throw();

    private:
        void* pData[4];
        NiPointer<TESObjectREFR> spRef;   // 0x20
        void* pMore[13];
    };

    // src: PC_PDB_2019 (CheckUnloadedRefsFunctor; member names are descriptive)
    struct CheckUnloadedRefsFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm);

        UnloadedRefSearch* pSearch;   // 0x00
        BGSRefAlias* pAlias;          // 0x08
        const TESQuest* pQuest;       // 0x10
        TimeBudget* pBudget;          // 0x18
    };

    // Collects the unloaded unique NPC references of each location; stops when the time budget runs out and
    // remembers the location to resume from.
    // src: PC_PDB_2019 0x1405f0450
    BSContainer::ForEachResult CheckUnloadedRefsFunctor::operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (pSearch->pResumeLocation)
        {
            if (pSearch->pResumeLocation == apForm)
                pSearch->pResumeLocation = 0;
        }
        else if (!apForm->IsDeleted())
        {
            BGSLocation* pLocation = static_cast<BGSLocation*>(apForm);
            FindUnloadedUniqueNPCRefsForAliasVisitor func(&pSearch->kResults, pAlias, pLocation, pQuest);
            pLocation->ForEachUniqueNPC(func);
            const TimeBudget* const pTimeBudget = pBudget;
            if (pTimeBudget && BSPrecisionTimer::GetTimer() - pTimeBudget->iStart > pTimeBudget->iLimit)
            {
                pSearch->pResumeLocation = pLocation;
                eResult = BSContainer::FOR_EACH_STOP;
            }
        }
        return eResult;
    }
}

BSContainer::ForEachResult (CheckUnloadedRefsFunctor::*const pUse)(TESForm*) = &CheckUnloadedRefsFunctor::operator();
}   // namespace f4m_1405f0450

// @f4 0x1405f05c0
namespace f4m_1405f05c0 {
uint64_t FUN_1405f5960(uint64_t);

bool FUN_1405f05c0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = FUN_1405f5960(arg2);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        if (!(static_cast<uint32_t>(callResult171) != value221)) {
            *reinterpret_cast<uint8_t*>(arg1) = 1;
        }
    }
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(arg1);
    return value321 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1405f05c0

// @f4 0x1405f0620
namespace f4m_1405f0620 {
uint64_t FUN_1405dbcf0(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t FUN_140389230(uint64_t, uint64_t);

uint32_t FUN_1405f0620(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 != value1) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1b);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg1 + 0x19);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    const uint64_t callResult1 = FUN_1405dbcf0(arg2, static_cast<uint32_t>(value6), static_cast<uint32_t>(value5), static_cast<uint32_t>(value4), static_cast<uint8_t>(static_cast<uint32_t>(value3)));
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_140389230(value8, arg2);
    return 1;
}
}   // namespace f4m_1405f0620

// @f4 0x1405f0680
namespace f4m_1405f0680 {
struct FindUnloadedUniqueActorForAliasVisitor;
struct Object2;
struct Object3;
struct Object4;

struct FindUnloadedUniqueActorForAliasVisitor
{
    Object4* m0; // +0x0
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1c];
    unsigned int m1c; // +0x1c
    unsigned short m20; // +0x20
    uint8_t pad22[0x6];
    void* m28; // +0x28
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x14];
    void* m18; // +0x18
};

extern void* DAT_145aa4288;
unsigned short FUN_1400f95e0(void*, void*);
unsigned char FUN_140380600(int);
unsigned char FUN_1405dbd90(int);

int FUN_1405f0680(FindUnloadedUniqueActorForAliasVisitor* apThis, Object3* aData)
{
    void* value;
    if (apThis->m8->m20 == 6)
    {
        value = apThis->m8->m28;
    }
    else
    {
        value = 0;
    }
    if ((void*)aData->m0 == (void*)value)
    {
        if ((((uint8_t)(apThis->m8->m1c >> 4) & 1)) != 0 || (FUN_1400f95e0(DAT_145aa4288, aData->m0)) == 0)
        {
            if ((((uint8_t)(apThis->m8->m1c >> 7) & 1)) != 0 || FUN_140380600(aData->m8) == 0)
            {
                if ((((uint8_t)(apThis->m8->m1c >> 9) & 1)) != 0 || FUN_1405dbd90(aData->m8) == 0)
                {
                    apThis->m0->m0 = aData->m8;
                    apThis->m0->m18 = aData->m10;
                }
            }
        }
        apThis->m10 = 1;
    }
    return (apThis->m10 == 0);
}
}   // namespace f4m_1405f0680

// @f4 0x1405f0740
namespace f4m_1405f0740 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Adds a copy of the item at the end; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(Allocator::data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

class BGSLocation;

// src: PC_PDB_2019 (TESBoundObject, TESActorBase, TESNPC)
class TESBoundObject : public TESForm
{
};

class TESActorBase : public TESBoundObject
{
};

class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (TESObjectREFR: the virtual functions up to SetObjectReference)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void SetEditorLocation(BGSLocation* apLocation);   // slot 79 (+0x278), named from its body
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void SetObjectReference(TESBoundObject* apObject);   // slot 170 (+0x550)
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    static bool IsFormReserved(unsigned int auiFormID);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    unsigned short GetDeadCount(TESActorBase* apActorBase);
};

extern TES* DAT_145aa4288;   // the world

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static void ClearCachedValues();
};

// src: PC_PDB_2019 (ConditionCheckParams)
struct ConditionCheckParams
{
    char cData[0x40];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
};

// src: PC_PDB_2019 (BGSRefAlias: the alias flags at 0x1c, the conditions at 0x40)
class BGSRefAlias
{
public:
    enum Flags
    {
        ALLOW_DEAD = 4,       // bit 0x10
        ALLOW_DISABLED = 7,   // bit 0x80
        ALLOW_RESERVED = 9,   // bit 0x200
    };

    bool GetFlag(Flags aeFlag) const { return (uiFlags >> aeFlag) & 1; }

    char cData00[0x1c];
    unsigned int uiFlags;          // 0x1c
    char cData20[0x40 - 0x20];
    TESCondition* pConditions;     // 0x40
};

// src: PC_PDB_2019 (UniqueNPCData: a unique actor's base, its reference and its editor location)
struct UniqueNPCData
{
    TESNPC* pNPC;              // 0x00
    unsigned int iRefID;       // 0x08
    BGSLocation* pEditorLoc;   // 0x10
};

namespace
{
    // src: PC_PDB_2019 (UNLOADED_NPC_DATA, 32 bytes)
    struct UNLOADED_NPC_DATA
    {
        unsigned int uiRefID;      // 0x00
        TESNPC* pNPC;              // 0x08
        void* pContext;            // 0x10 the visitor's context, copied as is
        BGSLocation* pLocation;    // 0x18
    };

    // Collects the unloaded unique actors that can fill an alias.
    // src: PC_PDB_2019 (FindUnloadedUniqueNPCRefsForAliasVisitor)
    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        BSContainer::ForEachResult operator()(const UniqueNPCData& aData);

        BSTArray<UNLOADED_NPC_DATA>* pResults;   // 0x00
        BGSRefAlias* pAlias;                     // 0x08
        char cData10[8];
        void* pContext;                          // 0x18
        TESObjectREFR* pTestRef;                 // 0x20 stands in for the reference while the conditions are checked
        ConditionCheckParams kParams;            // 0x28
    };
}

// Adds the actor when the alias allows it (dead, disabled, reserved) and its conditions pass with the actor in place.
// src: PC_PDB_2019 0x1405f0740
BSContainer::ForEachResult FindUnloadedUniqueNPCRefsForAliasVisitor::operator()(const UniqueNPCData& aData)
{
    if (aData.pNPC
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DEAD) || !DAT_145aa4288->GetDeadCount(aData.pNPC))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DISABLED) || !BGSLocation::IsRefDisabled(aData.iRefID))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_RESERVED) || !TESQuest::IsFormReserved(aData.iRefID)))
    {
        pTestRef->SetObjectReference(aData.pNPC);
        pTestRef->SetFormID(aData.iRefID, true);
        pTestRef->SetEditorLocation(aData.pEditorLoc);
        Script::ClearCachedValues();
        if (!pAlias->pConditions || pAlias->pConditions->IsTrue(kParams))
        {
            UNLOADED_NPC_DATA data;
            data.uiRefID = aData.iRefID;
            data.pNPC = aData.pNPC;
            data.pContext = pContext;
            data.pLocation = aData.pEditorLoc;
            pResults->Add(data);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405f0740

// @f4 0x1405f0ac0
namespace f4m_1405f0ac0 {
enum VisitResult
{
    Stop,
    Continue
};

struct Entry
{
    void* owner;
    uint32_t id;
    void* value;
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const Entry* GetEntry(uint32_t index) const
    {
        const Entry* entry = entries;
        return entry + index;
    }
};

struct Container
{
    uint8_t state[0x98];
    EntryArray contents;
};

struct FormAction;
struct EntryVisitor
{
    void* result;
    FormAction* action;
    bool found;
};

VisitResult FUN_1405f0680(EntryVisitor* visitor, const Entry* entry);

struct ContainerVisitor
{
    EntryVisitor* visitor;
    const Container* foundContainer;

    VisitResult FUN_1405f0ac0(const Container* container);
};

VisitResult ContainerVisitor::FUN_1405f0ac0(const Container* container)
{
    const uint32_t count = container->contents.count;
    EntryVisitor* entryVisitor = visitor;
    VisitResult result = Continue;
    for (uint32_t index = 0; index < count && result == Continue; ++index)
        result = FUN_1405f0680(entryVisitor, container->contents.GetEntry(index));

    if (visitor->found)
    {
        foundContainer = container;
        return Stop;
    }
    return Continue;
}
}   // namespace f4m_1405f0ac0

// @f4 0x1405f0b80
namespace f4m_1405f0b80 {
extern "C" void FUN_1405e75b0(void* self, void* out);

struct Cls_1405f0b80 {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint32_t f1c;
};

extern "C" uint32_t FUN_1405f0b80(void** self, Cls_1405f0b80* obj)
{
    uint8_t* base = static_cast<uint8_t*>(*self);
    struct {
        uint8_t flag;
        uint32_t value;
    } out;
    out.flag = 0;
    out.value = obj->f18;
    FUN_1405e75b0(base + 0x70, &out);
    if (out.flag != 0) {
        obj->f1c |= 0x800;
    } else {
        obj->f1c &= 0xFFFFF7FF;
    }
    return 1;
}
}   // namespace f4m_1405f0b80

// @f4 0x1405f0bd0
namespace f4m_1405f0bd0 {
// src: PC_PDB_2019 0x1405f0bd0
class BSExtraData;
class ExtraDataList;
struct BGSBaseAlias;
struct TESQuest;
struct SmartPtr_14000ac90;

struct Validated_1405f0bd0 { void* unk00; };

struct Entry_1405f0bd0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        const uint32_t* indirect;
        uint32_t inlineValue;
    };
    uint32_t count;
    uint32_t unk14;
};

struct BSReadWriteLock {
    uint8_t data[0x20];
    void LockForRead();
    void UnlockRead();
};

struct TESQuest {
    uint8_t pad0[0xb8];
    Entry_1405f0bd0* entries;
    uint8_t padc0[0x10];
    BSReadWriteLock state;
private:
    uint32_t GetAliasIndex(uint32_t id) const;
    friend struct TextDataClearFunc;
};

struct AliasVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    Validated_1405f0bd0* (*unk18)(BGSBaseAlias* alias);
};

struct BGSBaseAlias {
    AliasVtable* vtable;
    uint64_t unk08;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
    uint16_t eFillType;
};

struct RefCounted_1405f0bd0 {
    void** vtable;
    volatile long refCount;
};

struct FoundObject {
    uint8_t pad0[0x20];
    RefCounted_1405f0bd0 counter;
    uint8_t pad30[0xd0];
    ExtraDataList* extraDataList;
};

struct SmartPtr_14000ac90 { FoundObject* ptr; };

extern void* DAT_1459da838;
extern void* DAT_1458e29a8;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_145aa4390;

void* FUN_1401b0ec0(BGSBaseAlias* alias);
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);
void AssignStaticFixedString(void* data);

struct TextDataClearFunc {
    int operator()(BGSBaseAlias* apAlias);
};

int TextDataClearFunc::operator()(BGSBaseAlias* apAlias)
{
    if (apAlias == 0)
        return 1;

    Validated_1405f0bd0* validated = apAlias->vtable->unk18(apAlias);
    if (validated->unk00 != DAT_1459da838) {
        validated = apAlias->vtable->unk18(apAlias);
        if (validated->unk00 != DAT_1458e29a8)
            return 1;
    }

    unsigned int shifted = apAlias->uiFlags >> 14;
    bool skipCheck = (shifted & 1u) != 0;
    if (!skipCheck && FUN_1401b0ec0(apAlias) == 0)
        return 1;

    uint32_t aliasID = apAlias->uiAliasID;
    TESQuest* quest = apAlias->pOwningQuest;
    BSReadWriteLock* lock = &quest->state;

    lock->LockForRead();

    uint32_t handle = DAT_1438cce04;
    if (aliasID == 0xfffffffeu) {
        handle = DAT_145aa4390;
    } else {
        uint32_t index = quest->GetAliasIndex(aliasID);
        if (index != 0xffffffffu) {
            const Entry_1405f0bd0& entry = quest->entries[index];
            const uint32_t* valuePtr = (entry.count > 0)
                ? ((entry.flags & 0x80000000u) ? &entry.inlineValue : entry.indirect)
                : &DAT_1438cce04;
            handle = *valuePtr;
        }
    }

    if (lock != 0)
        lock->UnlockRead();

    SmartPtr_14000ac90 spref = { 0 };
    ResolveHandle_14000ac90(&handle, spref);
    FoundObject* found = spref.ptr;
    if (found == 0)
        return 1;

    BSExtraData* textData = GetTextDisplayDataExtraData(found->extraDataList);
    if (textData != 0)
        AssignStaticFixedString(textData);

    RefCounted_1405f0bd0* counter = &found->counter;
    long remaining = _InterlockedExchangeAdd(&counter->refCount, -1) - 1;
    if ((remaining & 0x3ff) == 0)
        ((void (*)(void*))counter->vtable[1])(counter);

    return 1;
}
}   // namespace f4m_1405f0bd0

// @f4 0x1405f0d30
namespace f4m_1405f0d30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405f0d30(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f0d30

// @f4 0x1405f0db0
namespace f4m_1405f0db0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405f0db0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f0db0

// @f4 0x1405f0e30
namespace f4m_1405f0e30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405f0e30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405f0e30

// @f4 0x1405f0e80
namespace f4m_1405f0e80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1405f0e80(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f0e80

// @f4 0x1405f0ed0
namespace f4m_1405f0ed0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

struct PooledObject
{
    void* vtable;
    uint64_t unk08;
    void* data;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
PooledObject* FUN_1405f0ed0(PooledObject* object, unsigned int flags)
{
    object->data = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f0ed0

// @f4 0x1405f0f20
namespace f4m_1405f0f20 {
// src: PC_PDB_2019 0x1405f0f20
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::`scalar deleting destructor'
// Shared/TESForms/Character/TESQuest.cpp

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void FUN_141b0f450(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void FUN_141b10fc0(void*);                  // BSTArrayBase::~BSTArrayBase
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

// The allocator subobject of BSTSmallArray<T,1>: a capacity word whose top bit
// says the elements live in the inline buffer, then the storage itself.
class SmallAllocator
{
public:
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[8];
    };

    __forceinline void* Data() const
    {
        return (m_uiCapacity & 0x80000000u) ? (void*)m_pInline : m_pHeap;
    }
};

// The array object: the allocator sits at offset 0 and the element count follows it.
class SmallArrayOfHandle : public SmallAllocator
{
public:
    unsigned int m_uiSize;
};

extern "C" void* FUN_1405f0f20(SmallArrayOfHandle* pArray, unsigned int uiFlags)
{
    if (pArray->Data() != 0) {
        ((BSTSmallArrayHeapAllocatorCore*)pArray)->Deallocate();
        pArray->m_uiSize = 0;
    }
    FUN_141b10fc0(&pArray->m_uiSize);

    if (uiFlags & 1) {
        MemoryManager* pManager = (MemoryManager*)DAT_1438cc980;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        pManager->Deallocate(pArray, false);
    }
    return pArray;
}
}   // namespace f4m_1405f0f20

// @f4 0x1405f0fa0
namespace f4m_1405f0fa0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbb948[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbb948;
    FUN_140151c30(80);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f0fa0
