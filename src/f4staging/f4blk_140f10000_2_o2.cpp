// src/f4staging/f4blk_140f10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x140f12200
namespace f4m_140f12200 {
struct Entry_140f12200
{
    uint32_t id;
    float distSq;
};

extern uint32_t DAT_145ac8e80;
extern uint32_t DAT_145ac8e88[];
extern Entry_140f12200 DAT_145ac8ef0[][64];

bool FUN_140f12200(const uint32_t* id, uint32_t limit, float radius, bool (*pred)(uint32_t*))
{
    uint32_t buf = DAT_145ac8e80;
    float r2 = radius * radius;
    Entry_140f12200* e = DAT_145ac8ef0[buf];
    uint32_t count = DAT_145ac8e88[buf];
    uint32_t i = 0;
    while (count != 0) {
        --count;
        if (i >= limit || !(r2 >= e->distSq)) break;
        bool ok = true;
        if (pred) {
            uint32_t tmp = e->id;
            ok = pred(&tmp);
        }
        if (ok) {
            if (e->id == *id) return true;
            ++i;
        }
        ++e;
    }
    return false;
}
}   // namespace f4m_140f12200

// @f4 0x140f123b0
namespace f4m_140f123b0 {
// src: PC_PDB_2019 0x140f123b0

// The node classes this visibility test walks are not part of the shared headers, so the part
// of them it needs is declared here.

class NiNode;

// The room-visibility service the test falls back to.
extern void* DAT_145aa4278;

// A global switch that turns the fade check off while the game is loading.
extern bool DAT_1438c4e44;

class Main
{
public:
    bool IsRoomVisible(NiNode* apNode);

    static Main* GetSingleton()
    {
        return (Main*)DAT_145aa4278;
    }
};

// A scene object: the virtual table, the parent link, the transforms and the flag word.
class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();

    // The object this one belongs to, or null for the root of the scene.
    virtual NiAVObject* GetOwner();

    unsigned __int64 m_reserved[4];       // 0x08, the name and property block
    NiNode* m_pkParent;                   // 0x28
    unsigned char m_transform[0xd8];      // 0x30, the transforms and the world bound
    unsigned __int64 m_uFlags;            // 0x108
    unsigned char m_tail[0x90];           // 0x110, the render state of derived objects
    float m_fFadeAmount;                  // 0x1a0
};

// An object is visible when it is not switched off, when the object owning it is not fading in
// and when the owning object's fade has not finished; otherwise the room test decides.
bool TestVisibility(NiAVObject* apObject)
{
    if (apObject)
    {
        bool isSwitchedOn = ((apObject->m_uFlags >> 14) & 1) == 1;
        if (isSwitchedOn)
        {
            NiAVObject* pOwner = apObject->GetOwner();
            if (pOwner)
            {
                bool ownerIsFadingIn = ((pOwner->m_uFlags >> 15) & 1) == 1;
                if (!ownerIsFadingIn && DAT_1438c4e44 && pOwner->m_fFadeAmount <= 0.0f)
                    return false;
            }
        }
        return Main::GetSingleton()->IsRoomVisible(apObject->m_pkParent);
    }
    return false;
}
}   // namespace f4m_140f123b0

// @f4 0x140f12420
namespace f4m_140f12420 {
namespace ProcessListJobs { void Clear(bool abTF); }

extern uint64_t DAT_145ad2780;
extern uint32_t DAT_145ad2790;
extern uint64_t DAT_145ad2798;
extern uint32_t DAT_145ad27a8;
extern uint64_t DAT_145ad27b0;
extern uint32_t DAT_145ad27c0;
void FUN_141b111f0(uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint32_t decref_38(int64_t * v2, int64_t * v5)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v5 + 8))(v5);
    }
    return count;
}

// src: PC_PDB_2019 0x140f12420
void ProcessListJobs::Clear(bool abTF)
{
    int64_t *v2;
    int64_t v4;
    int64_t *v5;
    int64_t *v6;
    uint64_t v7;

    if (DAT_145ad2780 != (uint64_t)((int64_t *)0x0)) {
        if (DAT_145ad2790 != 0) {
            v7 = (uint64_t)DAT_145ad2790;
            v6 = (int64_t *)(DAT_145ad2780);
            do {
                v4 = *v6;
                if (v4 != 0) {
                    DecRefCount((uint8_t *)(v4 + 0x20));
                }
                v6 = v6 + 2;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            FUN_141b111f0((uint8_t *)&DAT_145ad2780);
        }
        DAT_145ad2790 = 0;
    }
    if (DAT_145ad2798 != 0) {
        if (abTF) {
            FUN_141b111f0((uint8_t *)&DAT_145ad2798);
        }
        DAT_145ad27a8 = 0;
    }
    if (DAT_145ad27b0 != (uint64_t)((int64_t *)0x0)) {
        if (DAT_145ad27c0 != 0) {
            v7 = (uint64_t)DAT_145ad27c0;
            v6 = (int64_t *)(DAT_145ad27b0);
            do {
                v5 = (int64_t *)*v6;
                if (v5 != (int64_t *)0x0) {
                    v2 = v5 + 1;
                    decref_38(v2, v5);
                }
                v6 = v6 + 1;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            FUN_141b111f0((uint8_t *)&DAT_145ad27b0);
        }
        DAT_145ad27c0 = 0;
    }
    return;
}
}   // namespace f4m_140f12420

// @f4 0x140f12530
namespace f4m_140f12530 {
struct ActorUpdateJob
{
    void* actor;        // 0x00
    float timeStep;     // 0x08
    bool moves;         // 0x0c
};
extern ActorUpdateJob* DAT_145ad2780;       // the job data, one entry per actor
void FUN_140f1b0e0(ActorUpdateJob* job);

// Job function: the argument is the index of the job data.
void FUN_140f12530(void* jobIndex)
{
    FUN_140f1b0e0(&DAT_145ad2780[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))]);
}
}   // namespace f4m_140f12530

// @f4 0x140f12550
namespace f4m_140f12550 {
class Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
class ProcessLists
{
public:
    static void UpdateActorAnimScenegraph(const NiPointer<Actor>& actor);
};
struct ActorUpdateJob
{
    NiPointer<Actor> actor;     // 0x00
    float timeStep;             // 0x08
    bool moves;                 // 0x0c
};
extern ActorUpdateJob* DAT_145ad2780;       // the job data, one entry per actor

// Job function: the argument is the index of the job data.
void FUN_140f12550(void* jobIndex)
{
    ProcessLists::UpdateActorAnimScenegraph(DAT_145ad2780[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].actor);
}
}   // namespace f4m_140f12550

// @f4 0x140f12570
namespace f4m_140f12570 {
class MuzzleFlash;
namespace ProcessListJobs {
class MFJobData
{
public:
    void Process();

    MuzzleFlash* muzzleFlash;   // 0x00
    float timeStep;             // 0x08
    bool visible;               // 0x0c
};
}
extern ProcessListJobs::MFJobData* DAT_145ad2798;       // the job data, one entry per muzzle flash

// Job function of ProcessListJobs::AddMuzzleFlashJob: the argument is the index of the job data.
void FUN_140f12570(void* jobIndex)
{
    DAT_145ad2798[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].Process();
}
}   // namespace f4m_140f12570

// @f4 0x140f12590
namespace f4m_140f12590 {
uint64_t FUN_141d6c760(uint8_t);
uint64_t FUN_141d8c620(uint64_t, uint32_t);

extern uint64_t DAT_145ad27b0;

uint64_t FUN_140f12590(uint64_t arg1)
{
    FUN_141d6c760(1);
    const uint64_t value161 = DAT_145ad27b0;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value161 + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
    FUN_141d8c620(value251, 0);
    return FUN_141d6c760(static_cast<uint8_t>(0));
}
}   // namespace f4m_140f12590

// @f4 0x140f125d0
namespace f4m_140f125d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f125d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MuzzleFlash;

// What a queued muzzle flash job works on.
struct Unknown140f125d0JobData {
    Unknown140f125d0JobData(MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
        : pFlash(apFlash), fDeltaTime(afDeltaTime), bRemoved(abRemoved)
    {
    }

    MuzzleFlash* pFlash;
    float fDeltaTime;
    bool bRemoved;
};

// A BSTArray of muzzle flash job data on the heap allocator.
struct Unknown140f125d0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The muzzle flashes the queued jobs update.
extern Unknown140f125d0Array DAT_145ad2798;

// Updates the muzzle flash queued at the index it is given.
void FUN_140f12570(void* apData);

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved);

// Queues apFlash and adds a job that updates it.  src: PC_PDB_2019 0x140f125d0
void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
{
    Unknown140f125d0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145ad2798.allocator;
    uint32_t index = DAT_145ad2798.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         DAT_145ad2798.allocator.capacity, sizeof(Unknown140f125d0JobData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140f125d0JobData*>(DAT_145ad2798.allocator.data) + index) Unknown140f125d0JobData(apFlash, afDeltaTime, abRemoved);
    }
    arJobList.AddJob(FUN_140f12570, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace f4m_140f125d0

// @f4 0x140f12690
namespace f4m_140f12690 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f12690Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A scene graph object; its reference count sits at 0x08.  src: PC_PDB_2019 NiAVObject (NiRefObject base)
class NiAVObject {
public:
    virtual ~NiAVObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>.
struct Unknown140f12690Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The objects whose ragdoll velocities the queued jobs update.
extern Unknown140f12690Array DAT_145ad27b0;

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void RagdollVelocityUpdateJob(void* apData);
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj);

// Queues apObj and adds a job for it that updates its ragdoll velocity.  src: PC_PDB_2019 0x140f12690
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj)
{
    Unknown140f12690Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145ad27b0.allocator;
    uint32_t index = DAT_145ad27b0.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         DAT_145ad27b0.allocator.capacity, sizeof(NiPointer<NiAVObject>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<NiPointer<NiAVObject>*>(DAT_145ad27b0.allocator.data) + index) NiPointer<NiAVObject>(apObj);
    }
    arJobList.AddJob(RagdollVelocityUpdateJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace f4m_140f12690

// @f4 0x140f12780
namespace f4m_140f12780 {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// Vtable of BSTArrayBase::IAllocatorFunctor.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];

struct TESObjectREFR;

// Actor: reference-count field at +0x28 (lock inc dword ptr [actor+0x28]).  // src: PDB 1.10.155
struct Actor
{
    char pad[0x28];
    long m_uiRefCount;
};

// BSHandleRefObject embedded at TESObjectREFR+0x20.  // src: CommonLibF4
struct BSHandleRefObject
{
    void* vftable;
    long m_uiRefCount; // +8
};

struct TESObjectREFRWithRef
{
    char pad[0x20];
    BSHandleRefObject refObject;
};

// ProcessListJobs::ActorProcessData  // src: PDB 1.10.155
struct ActorProcessData
{
    TESObjectREFR* spActor;         // +0
    float fDelta;                   // +8
    unsigned char bRunMovement;     // +0xc
};

// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" ActorProcessData* DAT_145ad2780; // pBuffer
extern "C" unsigned DAT_145ad2788;          // iAllocSize
extern "C" BSTArrayBase DAT_145ad2790;      // BSTArrayBase subobject

// Allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    ActorProcessData** owner;
};

struct VATS;
extern "C" VATS* DAT_1458e2a30;         // src: PDB 1.10.155
extern "C" float DAT_145b5b6d0;         // appTimer.fDelta, src: PDB 1.10.155

struct JobListSlot
{
    void* m_pObject;
};

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" unsigned int FUN_141b10d80(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);
// ProcessListJobs::ActorProcessJob / ActorSGUpdateJob  // src: PDB 1.10.155
extern "C" void FUN_140f12530();
extern "C" void FUN_140f12550();
// VATS::GetUpdateMult  // src: PDB 1.10.155
extern "C" float FUN_140fe3da0(VATS* vats, const TESObjectREFR* refr);
// BSJobs::JobList::AddJob  // src: PDB 1.10.155
extern "C" void FUN_141b503d0(void* jobList, void* job, uint64_t index, void* arg);

// <lambda>::operator()  // src: PDB 1.10.155
void FUN_140f12780(JobListSlot* arActor, const TESObjectREFR** a2)
{
    AllocatorFunctorStorage functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = &DAT_145ad2780;

    unsigned int index = FUN_141b10d80(&DAT_145ad2790, &functor, DAT_145ad2788, 0x10u);

    functor.vftable = &DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* fresh = &DAT_145ad2780[index];
        if (fresh != nullptr)
        {
            fresh->spActor = nullptr;
            fresh->fDelta = 0.0f;
            fresh->bRunMovement = 0;
        }
    }

    ActorProcessData* data = &DAT_145ad2780[index];
    TESObjectREFR* newActor = (TESObjectREFR*)*a2;
    TESObjectREFR* oldActor = data->spActor;

    if (oldActor != newActor)
    {
        if (newActor != nullptr)
            _InterlockedIncrement(&((Actor*)newActor)->m_uiRefCount);
        data->spActor = newActor;

        if (oldActor != nullptr)
        {
            BSHandleRefObject* ref = &((TESObjectREFRWithRef*)oldActor)->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                typedef void (*ReleaseFn)(BSHandleRefObject*);
                ((ReleaseFn)((void**)ref->vftable)[1])(ref);
            }
        }
    }

    float scale = DAT_145b5b6d0;
    float result = scale * FUN_140fe3da0(DAT_1458e2a30, *a2);
    data->fDelta = result;

    Actor* actor = (Actor*)arActor[0].m_pObject;
    data->bRunMovement = *(unsigned char*)((char*)actor + 0x215);

    FUN_141b503d0(arActor[1].m_pObject, (void*)&FUN_140f12530, index, nullptr);
    FUN_141b503d0(arActor[2].m_pObject, (void*)&FUN_140f12550, index, nullptr);
}
}   // namespace f4m_140f12780

// @f4 0x140f128f0
namespace f4m_140f128f0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct TESObjectCELL {
    uint8_t unk00[0x44];
    uint8_t cellState;
};

struct ProcessData {
    uint8_t unk00[0x28];
    void* target;
};

class TESForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual ProcessData* GetProcessData();

    BSHandleRefObject handleRefObject;
    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unkC0[0x300 - 0xc0];
    void* currentProcess;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

template <class T> struct NiPointer {
    T* ptr;
};

struct ActorCollector {
    void Collect(Actor* actor);

    void* handleList;
    void* actors;
};

struct FlagSetter {
    bool* result;
};

extern TESObjectREFR* DAT_1459d6fd0;

__declspec(noalias) bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);
bool FUN_140e6e3d0(Actor* actor);
bool FUN_1403f3ae0(Actor* actor);
int FUN_140db8920(Actor* actor);
bool FUN_140024370(Actor* actor);
const uint32_t* FUN_140e2a270(void* process, uint32_t* handle);
const uint32_t* FUN_140d89690(Actor* actor, uint32_t* handle);
void FUN_140d4ae10(void* list, const uint32_t* handle);
void FUN_140f12780(void* array, const NiPointer<Actor>& actor);
bool FUN_1404de3d0(Actor* actor);
void FUN_140f16a00(Actor* actor, void* list);
bool FUN_140e2a340(void* process);
bool FUN_140e2a360(void* process);
void* FUN_140e79180(void* process, Actor* actor);
void FUN_140f16570(void* group, FlagSetter* setter);

__forceinline void ActorCollector::Collect(Actor* actor)
{
    if (!FUN_1403f3ae0(actor)) {
        bool handled = false;
        if (FUN_140db8920(actor) == 0) {
            if (FUN_140024370(actor)) {
                return;
            }
            if (actor->currentProcess) {
                uint32_t handle;
                const uint32_t* processHandle = FUN_140e2a270(actor->currentProcess, &handle);
                SmartPtr_14000ac90 ref;
                ref.ptr = 0;
                ResolveHandle_14000ac90(processHandle, ref);
                TESObjectREFR* refr = ref.ptr;
                if (refr) {
                    Actor* other = refr->formType == 0x41 ? static_cast<Actor*>(refr) : 0;
                    if (other && FUN_140db8920(other) == 0) {
                        handled = true;
                        uint32_t actorHandle;
                        FUN_140d4ae10(this->handleList, FUN_140d89690(actor, &actorHandle));
                    }
                    refr->handleRefObject.DecRef();
                }
            }
            if (handled) {
                return;
            }
        }
        NiPointer<Actor> pointer;
        pointer.ptr = actor;
        actor->handleRefObject.IncRef();
        FUN_140f12780(this->actors, pointer);
        actor->handleRefObject.DecRef();
        if (FUN_1404de3d0(actor)) {
            FUN_140f16a00(actor, this->handleList);
        }
    } else {
        if (actor->currentProcess) {
            bool add;
            if (FUN_140e2a340(actor->currentProcess) || FUN_140e2a360(actor->currentProcess)) {
                add = true;
            } else {
                add = false;
                void* group = FUN_140e79180(actor->currentProcess, actor);
                if (group) {
                    FlagSetter setter;
                    setter.result = &add;
                    FUN_140f16570(group, &setter);
                }
                if (!add) {
                    return;
                }
            }
            NiPointer<Actor> pointer;
            pointer.ptr = actor;
            actor->handleRefObject.IncRef();
            FUN_140f12780(this->actors, pointer);
            actor->handleRefObject.DecRef();
        }
    }
}

uint32_t FUN_140f128f0(ActorCollector* collector, TESForm* form)
{
    Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor->parentCell && actor->parentCell->cellState == 8 && !actor->IsDeleted() &&
        !actor->IsDisabled() && actor != DAT_1459d6fd0 && FUN_140e6e3d0(actor) &&
        actor->GetProcessData() && actor->GetProcessData()->target) {
        collector->Collect(actor);
    }
    return 1;
}
}   // namespace f4m_140f128f0

// @f4 0x140f12be0
namespace f4m_140f12be0 {
uint64_t FUN_141da6e10(uint64_t);

bool FUN_140f12be0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = FUN_141da6e10(arg2);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value261) = 1;
        }
    }
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value321);
    return value371 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f12be0

// @f4 0x140f12ee0
namespace f4m_140f12ee0 {
// Bounding-volume types of the physics library.  src: PDB 1.10.155
struct hkVector4f
{
    __m128 m_quad;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

// Collision filter information of one rigid body.  src: PDB 1.10.155
struct CFilter
{
    unsigned int uiFilter;
};

struct bhkNPCollisionObject;

// bhkNPCollisionObject::GetCollisionFilterInfo / bhkNPCollisionObject::GetAabb
// src: PDB 1.10.155
CFilter* FUN_141d80640(bhkNPCollisionObject* apCollisionObject, CFilter* apFilter);
void FUN_141d810c0(bhkNPCollisionObject* apCollisionObject, hkAabb* apAabb);

// Visitor that merges the bounds of a collision object into an accumulated box.
// src: PDB 1.10.155
struct NPBoundsUnionVisitor
{
    hkAabb* m_pBounds;

    int operator()(bhkNPCollisionObject* apCollisionObject) const;
};

int NPBoundsUnionVisitor::operator()(bhkNPCollisionObject* apCollisionObject) const
{
    CFilter filter;
    if ((FUN_141d80640(apCollisionObject, &filter)->uiFilter & 0x7F) != 0x1E)
    {
        hkAabb bodyAabb;
        FUN_141d810c0(apCollisionObject, &bodyAabb);
        hkAabb* bounds = m_pBounds;
        bounds->m_min.m_quad = _mm_min_ps(bounds->m_min.m_quad, bodyAabb.m_min.m_quad);
        bounds->m_max.m_quad = _mm_max_ps(bounds->m_max.m_quad, bodyAabb.m_max.m_quad);
    }
    return 0;
}
}   // namespace f4m_140f12ee0

// @f4 0x140f12f70
namespace f4m_140f12f70 {
// src: PC_PDB_2019 0x140f12f70

namespace {

class TESObjectREFR;
class TESObjectCELL;
class AIProcess;
class NiAVObject;
class Actor;

struct NiPoint3
{
	NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	NiPoint3() : x(0), y(0), z(0) {}
	float x;
	float y;
	float z;

	float& operator[](int aiIndex)
	{
		return (&x)[aiIndex];
	}

	const float& operator[](int aiIndex) const
	{
		return (&x)[aiIndex];
	}
};

// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
	NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
	NiPoint3A() : NiPoint3() {}
	NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
	float SqrLength() const  // src: PDB 1.10.155 (0x140026950)
	{
		__m128 kLanes = _mm_mul_ps(*reinterpret_cast<const __m128*>(this),
			*reinterpret_cast<const __m128*>(this));
		__m128 kSwapped = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(2, 1, 2, 1));
		kLanes = _mm_add_ss(kLanes, kSwapped);
		kSwapped = _mm_shuffle_ps(kSwapped, kSwapped, _MM_SHUFFLE(1, 1, 1, 1));
		return _mm_cvtss_f32(_mm_add_ss(kLanes, kSwapped));
	}
};

class NiAVObject
{
public:
	unsigned char gap_000[0x28];
	NiAVObject* m_pkParent;
};

struct TESObjectREFR_vtbl
{
	void* gap_000[0x8c];
	NiAVObject* (__fastcall* Get3D)(TESObjectREFR* apThis);
};

class BSScrapArrayAllocator
{
public:
	void* scrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
	unsigned char gap_000[0x44];
	unsigned char cCellState;
};

class TESObjectREFR
{
public:
	TESObjectREFR_vtbl* vftable;
	const void* pSourceFileArray;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
	unsigned char gap_01b[0xb8 - 0x1b];
	TESObjectCELL* pParentCell;
	unsigned char gap_0c0[0xd0 - 0xc0];
	NiPoint3 Location;

	bool GetEditorDead() const;  // src: PDB 1.10.155

	bool IsDeleted() const  // src: reasoned
	{
		return ((iFormFlags >> 5) & 1) != 0;
	}

	bool IsDisabled() const  // src: reasoned
	{
		return ((iFormFlags >> 11) & 1) != 0;
	}
};

class Actor : public TESObjectREFR
{
public:
	unsigned char gap_0e0[0x300 - 0xe0];
	AIProcess* pCurrentProcess;
};

class BSClothExtraData
{
};

class AIProcess
{
public:
	const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>*
		GetClothExtraDataCache(const Actor& arActor) const;  // src: PDB 1.10.155
};

struct ActorDistance
{
	Actor* pActor;
	float fDistanceSq;
};

struct ActorRangeContext
{
	const NiPoint3* pPoint;
	BSTArray<ActorDistance, BSScrapArrayAllocator>* pList;
};

struct ScrapAllocatorFunctor
{
	const void** vtable;
	BSScrapArrayAllocator* allocator;
};

extern "C" const void* DAT_142c49db8[];
}

extern "C" bool FUN_1403f3ae0(void* apObject);
extern "C" const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* FUN_140e79180(void* apProcess, void* apActor);
extern "C" uint32_t FUN_141b10d80(void* apBase, void* apFunctor, uint32_t auiCapacity, uint32_t auiElementSize);

int FUN_140f12f70(ActorRangeContext* apContext, TESObjectREFR* arRef)
{
	Actor* pActor = nullptr;
	if (arRef->cFormType == 0x41)
		pActor = static_cast<Actor*>(arRef);

	TESObjectCELL* pParentCell = pActor->pParentCell;
	if (FUN_1403f3ae0(pActor) && pParentCell != nullptr && pParentCell->cCellState == 8)
	{
		if (!pActor->IsDeleted() && !pActor->IsDisabled())
		{
			if (pActor->vftable->Get3D(pActor) != nullptr
				&& pActor->vftable->Get3D(pActor)->m_pkParent != nullptr)
			{
				AIProcess* pProcess = pActor->pCurrentProcess;
				if (pProcess != nullptr)
				{
					const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* pCache =
						FUN_140e79180(pProcess, pActor);
					if (pCache != nullptr && pCache->size > 0)
					{
						BSTArray<ActorDistance, BSScrapArrayAllocator>* pList = apContext->pList;
						const uint32_t uiCapacity = pList->capacity;
						struct F2 { float x, y; } f;
						f.x = apContext->pPoint->x - pActor->Location.x;
						f.y = apContext->pPoint->y - pActor->Location.y;
						NiPoint3A delta;
						delta.x = f.x;
						delta.z = apContext->pPoint->z - pActor->Location.z;
						delta.y = f.y;
						float fDistanceSq = delta.SqrLength();

						ScrapAllocatorFunctor functor;
						functor.vtable = DAT_142c49db8;
						functor.allocator = pList;
						uint32_t index = FUN_141b10d80(reinterpret_cast<char*>(pList) + 0x18, &functor, uiCapacity, sizeof(ActorDistance));
						ActorDistance* pSlot = static_cast<ActorDistance*>(pList->data) + index;
						if (pSlot != nullptr)
						{
							pSlot->fDistanceSq = fDistanceSq;
							pSlot->pActor = pActor;
						}
					}
				}
			}
		}
	}

	return 1;
}
}   // namespace f4m_140f12f70
