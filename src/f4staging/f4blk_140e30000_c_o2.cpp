// src/f4staging/f4blk_140e30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e3c000
namespace f4m_140e3c000 {
// src: PC_PDB_2019 0x140e3c000
class NiAVObject {};
class TESForm;
class TESObjectREFR;
class ExtraDataList;
class Actor;
class Calendar;
class bhkWorld;
extern "C" float FUN_140d1dae0(void* p);
extern "C" Calendar* DAT_1458d0ac0;
extern "C" const float DAT_142d411d8;
extern "C" const float DAT_142d42588;
class TESObjectREFR { public: virtual NiAVObject* Get3D() const; };
class TESForm { public: void SetHavokDeath(bool b); };
class ExtraDataList { public: void SetRagDollData(TESObjectREFR* p); };
class Calendar { public: float GetTimeScale() const; };
class bhkWorld { public: static bool IsActive(NiAVObject* obj, bool a, bool b); };
class Actor {
public:
    char pad0[0x100];
    ExtraDataList* m_extraData;
    void DoDeathStuff();
};
class HighProcessData;
class AIProcess {
    char pad0[0x10];
    HighProcessData* pHigh;
    char pad1[0x30];
    float fHourLastProcessed;
public:
    void FinishDying(Actor* apActor);
};
void AIProcess::FinishDying(Actor* apActor)
{
    if (pHigh)
    {
        bool active = bhkWorld::IsActive(((TESObjectREFR*)apActor)->TESObjectREFR::Get3D(), true, false);
        if (active)
        {
            float last = fHourLastProcessed;
            float hour = FUN_140d1dae0(DAT_1458d0ac0);
            float elapsed;
            if (!(hour >= last))
                elapsed = last + 23.0f - hour;
            else
                elapsed = hour - last;
            float threshold = DAT_1458d0ac0->GetTimeScale() * DAT_142d42588;
            bool skip = threshold > elapsed;
            bool* pskip = &skip;
            if (*pskip)
                return;
        }
        apActor->DoDeathStuff();
        void** vtable = *(void***)apActor;
        ((void (*)(void*, int))vtable[0x420 / 8])(apActor, 0);
        ((TESForm*)apActor)->SetHavokDeath(true);
        apActor->m_extraData->SetRagDollData((TESObjectREFR*)apActor);
    }
}
}   // namespace f4m_140e3c000

// @f4 0x140e3c0d0
namespace f4m_140e3c0d0 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" bool FUN_141ac8630(void* self);
extern "C" uint8_t DAT_143841aa8;

extern "C" bool FUN_140e3c0d0(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
    if (obj != nullptr) {
        obj += 0x3CC;
    } else {
        obj = &DAT_143841aa8;
    }
    if (FUN_141ac81f0(obj)) {
        if (!FUN_141ac8630(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e3c0d0

// @f4 0x140e3c120
namespace f4m_140e3c120 {
struct Inner_140e3c120 {
    char pad00[0xc];
    uint32_t flags;         // 0x0c
};

struct Middle_140e3c120 {
    char pad00[0x4a0];
    Inner_140e3c120* inner; // 0x4a0
};

struct Owner_140e3c120 {
    char pad00[0x10];
    Middle_140e3c120* middle;   // 0x10

    bool FUN_140e3c120();
};

bool Owner_140e3c120::FUN_140e3c120()
{
    if (middle) {
        Inner_140e3c120* inner = middle->inner;
        if (inner) {
            uint32_t state = inner->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140e3c120

// @f4 0x140e3c160
namespace f4m_140e3c160 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    struct EntryBase
    {
        ID id;
        volatile long control;
        uint32_t State() const { return control & 0x70000000; }
    };
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry : public EntryBase {};
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipTraits;
typedef BSResource::Entry<LipSynchAnim*, LipTraits::CArgs> LipAnimEntry;

struct HighProcessData
{
    const LipAnimEntry* LipAnim() const { return FieldAt<LipAnimEntry*>(this, 0x4a0); }
};

class AIProcess
{
public:
    bool GetWaitingforLipFile() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x10000000 || state == 0x20000000;
    }

    bool GetLipFileFailed() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x50000000 || state == 0;
    }

    bool GetLipQueued() const;
};

// src: PC_PDB_2019 0x140e3c160
bool AIProcess::GetLipQueued() const
{
    return GetWaitingforLipFile() && !GetLipFileFailed();
}
}   // namespace f4m_140e3c160

// @f4 0x140e3c1c0
namespace f4m_140e3c1c0 {
// The wrapper reached through the owner: the pointer at +0x4a0.  src: reasoned name
struct KindHolder {
    char pad00[0x0c];
    uint32_t m_uiKind;   // +0x0c
};

// The object reached first; it holds the kind holder.  src: reasoned name
struct KindSource {
    char pad00[0x4a0];
    KindHolder* m_pHolder;   // +0x4a0
};

// The queried object: the source at +0x10.  src: reasoned name
struct KindOwner {
    char pad00[0x10];
    KindSource* m_pSource;   // +0x10
};

// Reports whether the owner's kind field is one of the two accepted values.
// src: reasoned name
bool FUN_140e3c1c0(KindOwner* pOwner)
{
    if (pOwner->m_pSource && pOwner->m_pSource->m_pHolder)
    {
        uint32_t uiKind = pOwner->m_pSource->m_pHolder->m_uiKind;
        if ((uiKind & 0x70000000) == 0x50000000 ||
            (uiKind & 0x70000000) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_140e3c1c0

// @f4 0x140e3c200
namespace f4m_140e3c200 {
// A form whose type sits in bits 28-30 of its flags.
struct Form_140e3c200
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    void*    data;  // 0x20
};

struct Actor_140e3c200
{
    uint8_t         unk000[0x4a0];
    Form_140e3c200* form; // 0x4a0

    // The form when it is of type 3 or 4.
    Form_140e3c200* GetTypedForm() const
    {
        if (form)
        {
            uint32_t type = form->flags & 0x70000000;
            if (type == 0x30000000 || type == 0x40000000)
            {
                return form;
            }
        }
        return NULL;
    }
};

struct Object_140e3c200
{
    void* FUN_140e3c200() const;

    uint8_t          unk00[0x10];
    Actor_140e3c200* actor; // 0x10
};

void* Object_140e3c200::FUN_140e3c200() const
{
    if (actor)
    {
        Form_140e3c200* form = actor->GetTypedForm();
        if (form)
        {
            return form->data;
        }
    }
    return NULL;
}
}   // namespace f4m_140e3c200

// @f4 0x140e3c250
namespace f4m_140e3c250 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145ac74f8;

// The part's member at +0x4a0.  src: reasoned name
struct Part {
    char unknown000[0x4a0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e3c250() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e3c250() const
{
    return part ? &part->member : &DAT_145ac74f8;
}
}   // namespace f4m_140e3c250

// @f4 0x140e3c270
namespace f4m_140e3c270 {
extern "C" void FUN_140427400(void* self);

extern "C" void FUN_140e3c270(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x10);
    if (obj != nullptr) {
        FUN_140427400(reinterpret_cast<uint8_t*>(obj) + 0x4A0);
        uint8_t* q = *reinterpret_cast<uint8_t**>(p + 0x10);
        *reinterpret_cast<uint32_t*>(q + 0x4A8) = 0;
    }
}
}   // namespace f4m_140e3c270

// @f4 0x140e3c2b0
namespace f4m_140e3c2b0 {
class Actor;
class BSFaceGenNiNode;
class LipSynchAnim;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class Args>
    class Entry;

    // src: PC_PDB_2019 0x140011ed0
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019 0x1400dabd0
    template <class T, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        EntryQueue<T> buckets[BucketCount];
        unsigned int currentBucket;
    };

    // src: PC_PDB_2019 0x1401d9120
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry(nullptr) {}

        RHandleType& operator=(T* entry);
        operator bool() const { return entry != nullptr; }
        T* GetEntry() const { return entry; }

    private:
        T* entry;
    };

    // src: PC_PDB_2019 0x141b6e100
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

// src: PC_PDB_2019 0x140011ed0
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipAnimDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipAnimDB> LipAnimDBTraits;
typedef BSResource::Entry<LipSynchAnim*, LipAnimDBTraits::CArgs> LipAnimEntry;
typedef BSResource::RHandleType<LipAnimEntry, LipAnimDB> LipAnimHandle;
typedef BSResource::EntryBucketQueue<LipAnimEntry, 2> LipAnimReleaseQueue;

// src: PC_PDB_2019 0x1401d8790
struct LipAnimDatabaseLayout
{
    std::aligned_storage<0x2700, 8>::type entryDBState;
    LipAnimReleaseQueue releaseQueue;
};

extern LipAnimDatabaseLayout* DAT_1458d0790;

// src: PC_PDB_2019 0x1409c45e0
class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

private:
    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

namespace NonMorphFaceManagement
{
    // src: PC_PDB_2019 0x1409c45e0
    struct InstanceData
    {
        void* activeInstance; // src: reasoned name for the active face instance.
    };

    void SpeakSound(InstanceData& data, const LipAnimHandle& handle, BSSoundHandle sound);
}

// src: PC_PDB_2019 0x140e690c0
struct HighProcessData
{
    NonMorphFaceManagement::InstanceData faceInstance;
    std::aligned_storage<0x498, 8>::type processState;
    LipAnimHandle lipAnim;
};

// src: PC_PDB_2019 0x140668e70
class BSFaceGenAnimationData
{
public:
    void SetLipSynchAnimResource(LipAnimHandle& handle);
};

// src: reasoned dispatch layout for the face node accessor.
struct ActorFaceDispatch
{
    std::aligned_storage<0x460, 8>::type earlierMethods;
    BSFaceGenNiNode* (*GetFaceNodeSkinned)(Actor* actor); // src: PC_PDB_2019 0x140da21d0
};

// src: PC_PDB_2019 0x140e3c2b0
class Actor
{
public:
    const ActorFaceDispatch* faceDispatch;
};

// src: PC_PDB_2019 0x140e3c2b0
class AIProcess
{
public:
    void ClearLipAnim(Actor* apActor);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor); // src: PC_PDB_2019 0x140e703c0

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3c2b0
void AIProcess::ClearLipAnim(Actor* apActor)
{
    if (!pHigh)
        return;

    if (pHigh->lipAnim && pHigh->faceInstance.activeInstance)
    {
        LipAnimHandle&& emptyHandle = LipAnimHandle();
        NonMorphFaceManagement::SpeakSound(pHigh->faceInstance, emptyHandle, BSSoundHandle());
        if (LipAnimEntry* entry = emptyHandle.GetEntry())
        {
            LipAnimDatabaseLayout* database = DAT_1458d0790;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
            {
                LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                const unsigned int completedBuckets = nextBucket & ~1u;
                releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
            }
        }
    }

    pHigh->lipAnim = nullptr;

    if (apActor && apActor->faceDispatch->GetFaceNodeSkinned(apActor))
    {
        BSFaceGenAnimationData* faceData = GetFaceAnimationData(*apActor);
        if (faceData)
        {
            LipAnimHandle hanim;
            faceData->SetLipSynchAnimResource(hanim);
            if (LipAnimEntry* entry = hanim.GetEntry())
            {
                LipAnimDatabaseLayout* database = DAT_1458d0790;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
                {
                    LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                    const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                    const unsigned int completedBuckets = nextBucket & ~1u;
                    releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
                }
            }
        }
    }
}
}   // namespace f4m_140e3c2b0

// @f4 0x140e3c400
namespace f4m_140e3c400 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3c400(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57e] = v; }
}   // namespace f4m_140e3c400

// @f4 0x140e3c420
namespace f4m_140e3c420 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1406]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c420

// @f4 0x140e3c440
namespace f4m_140e3c440 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x592.  src: reasoned name
struct Part {
    char unknown000[0x592];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e3c440() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e3c440() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e3c440

// @f4 0x140e3c460
namespace f4m_140e3c460 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3c460(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x592] = v; }
}   // namespace f4m_140e3c460

// @f4 0x140e3c480
namespace f4m_140e3c480 {
// The part's value at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e3c480() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e3c480() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3c480

// @f4 0x140e3c4a0
namespace f4m_140e3c4a0 {
// The part's setting at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3c4a0(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e3c4a0(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3c4a0

// @f4 0x140e3c4c0
namespace f4m_140e3c4c0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1405]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c4c0

// @f4 0x140e3c4e0
namespace f4m_140e3c4e0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3c4e0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57d] = v; }
}   // namespace f4m_140e3c4e0

// @f4 0x140e3c500
namespace f4m_140e3c500 {
extern "C" void FUN_140d70540(void* self, void* other);

struct Obj_140e3c500 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* FUN_140e3c500(Obj_140e3c500* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        FUN_140d70540(arg, p + 0x328);
        return self->ptr10 + 0x328;
    }
    return static_cast<uint8_t*>(arg) + 0xD0;
}
}   // namespace f4m_140e3c500

// @f4 0x140e3c550
namespace f4m_140e3c550 {
extern "C" bool FUN_140e641b0(void* self, void* arg);
extern "C" void FUN_140e615a0(void* self, void* a, void* b);

struct Cls_140e3c550 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_140e3c550_target {
    uint8_t unk00[0x4aa];
    uint8_t flag4aa;
};

extern "C" void FUN_140e3c550(Cls_140e3c550* self, void* a, void* b)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (!FUN_140e641b0(p, b)) {
            reinterpret_cast<Cls_140e3c550_target*>(self->ptr08)->flag4aa = 1;
            FUN_140e615a0(self->ptr08, a, b);
        }
    }
}
}   // namespace f4m_140e3c550

// @f4 0x140e3c5b0
namespace f4m_140e3c5b0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AA(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1194]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c5b0

// @f4 0x140e3c5d0
namespace f4m_140e3c5d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e3c5d0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e3c5d0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e3c5d0

// @f4 0x140e3c5f0
namespace f4m_140e3c5f0 {
struct MiddleHighProcessData;
struct Actor;

// Actor's virtual table: only the slot this unit calls is named.  src: PDB 1.10.155
struct ActorVirtualTable
{
    unsigned char unknown[0x7F0];
    bool (*IsInCombat)(Actor *arActor);
};

struct Actor
{
    ActorVirtualTable *vtable;
};

// Middle-high process flags touched here.  src: PDB 1.10.155
struct __declspec(align(8)) MiddleHighProcessData
{
    unsigned char unknown[0x4AA];
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};

struct AIProcess
{
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;

    void DisableLookAt(Actor *arActor);  // src: PDB 1.10.155
};

void FUN_140e61740(MiddleHighProcessData *apData);
void FUN_140dafed0(Actor *arActor);

// AIProcess::DisableLookAt  src: PDB 1.10.155
void AIProcess::DisableLookAt(Actor *arActor)
{
    if (pMiddleHigh != nullptr)
    {
        pMiddleHigh->bLookAt = false;
        FUN_140e61740(pMiddleHigh);
        if (pMiddleHigh != nullptr)
        {
            if (pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange &&
                !arActor->vtable->IsInCombat(arActor))
            {
                FUN_140dafed0(arActor);
            }
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
        }
    }
}
}   // namespace f4m_140e3c5f0

// @f4 0x140e3c660
namespace f4m_140e3c660 {
uint64_t FUN_140dafad0(uint64_t, uint64_t, float, float, float);

extern float DAT_142c48d60;
extern float DAT_142c9bdc0;

uint64_t FUN_140e3c660(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return arg2;
    }
    const float value2 = DAT_142c48d60;
    const float value3 = DAT_142c9bdc0;
    FUN_140dafad0(arg2, arg3, value3, value2, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5 + 0x4bb) = 1;
    return value5;
}
}   // namespace f4m_140e3c660

// @f4 0x140e3c6b0
namespace f4m_140e3c6b0 {
extern "C" void FUN_140dafed0(void* self);

struct Cls_140e3c6b0 {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_140e3c6b0_arg {
    void** vtable;
};

extern "C" void FUN_140e3c6b0(Cls_140e3c6b0* self, Cls_140e3c6b0_arg* arg)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (p[0x4bb] != 0) {
            void** vtbl = arg->vtable;
            typedef bool (*Fn)(void*);
            bool r = reinterpret_cast<Fn>(vtbl[0x7f0 / 8])(arg);
            if (!r) {
                FUN_140dafed0(arg);
            }
        }
        self->ptr08[0x4bb] = 0;
    }
}
}   // namespace f4m_140e3c6b0

// @f4 0x140e3c710
namespace f4m_140e3c710 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4BB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1211]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c710

// @f4 0x140e3c730
namespace f4m_140e3c730 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1391]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3c730

// @f4 0x140e3c750
namespace f4m_140e3c750 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3c750(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56f] = v; }
}   // namespace f4m_140e3c750

// @f4 0x140e3c770
namespace f4m_140e3c770 {
// AIProcess::CanForceGreet // src: PDB 1.10.155

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct TESObjectCELL;
struct TESBoundObject;
struct AIProcess;
struct Actor;

enum SIT_SLEEP_STATE // src: PDB 1.10.155
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_IS_SLEEPING = 7
};

struct VATS // src: PDB 1.10.155
{
    char m_pad0[0x40];
    int eMode; // 0x40 // src: PDB 1.10.155
};

struct TESPackage // src: PDB 1.10.155
{
    char m_pad0[0x24];
    struct
    {
        unsigned char cPackType; // 0x24 // src: PDB 1.10.155
    } PackData;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis(); // src: PDB 1.10.155
    unsigned int m_uiRefCount; // src: PDB 1.10.155
};

struct OBJ_REFR // src: PDB 1.10.155
{
    NiPoint3 angle;
    float m_padAngle;
    NiPoint3 location;
    float m_padLoc;
    TESBoundObject* pObjectReference;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char m_pad0[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20
    char m_pad1[0x90];
    OBJ_REFR data; // 0xC0
};

struct ActorState // src: PDB 1.10.155
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void unk0f();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1a();
    virtual void unk1b();
    virtual void unk1c();
    virtual void unk1d();
    virtual void unk1e();
    virtual void unk1f();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const; // 0x24 (offset 0x120)
};

struct Actor // src: PDB 1.10.155
{
    char m_pad0[0xB8];
    TESObjectCELL* pParentCell; // 0xB8
    OBJ_REFR data;              // 0xC0 -> location at 0xD0
    char m_pad1[0x40];          // 0x128
    ActorState ActorState;      // 0x128
    char m_pad2[0x1D0];         // 0x300
    AIProcess* pCurrentProcess; // 0x300
};

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int m_handle;
};

template <typename T>
struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh; // 0x10

    bool FUN_140e3c770(Actor* apActor); // src: PDB 1.10.155 - AIProcess::CanForceGreet
};

extern const float DAT_142cbb420;
extern VATS* DAT_1458e2a30;
extern Actor* DAT_145aa4388;

bool FUN_140daa4c0(Actor* apActor, Actor* apTarget, int aPriority);
TESPackage* FUN_140da8e60(Actor* apActor);
float FUN_140d86f30(Actor* apActor, const NiPoint3* apLocation, TESObjectCELL* apCell, void* apReserved);
const BSPointerHandle* FUN_140e75370(AIProcess* apProcess, BSPointerHandle* apHandle);
void FUN_14000ac90(const BSPointerHandle* apHandle, BSPointerHandleSmartPointer<TESObjectREFR>* apSmartPtr);
bool FUN_1403151f0(TESBoundObject* apBoundObject, TESObjectREFR* apRefr);

bool AIProcess::FUN_140e3c770(Actor* apActor)
{
    if (this->pHigh)
    {
        if (DAT_1458e2a30->eMode != 0)
            return false;
    }
    else
    {
        return false;
    }

    if (!FUN_140daa4c0(apActor, DAT_145aa4388, 3))
        return false;

    SIT_SLEEP_STATE v4 = DAT_145aa4388->ActorState.DoGetSitSleepState();
    if (FUN_140da8e60(DAT_145aa4388) != nullptr && FUN_140da8e60(DAT_145aa4388)->PackData.cPackType == 6)
        return false;

    if (v4 != SIT_SLEEP_NORMAL && v4 != SIT_SLEEP_IS_SITTING)
        return false;

    if (FUN_140d86f30(DAT_145aa4388, &DAT_145aa4388->data.location, DAT_145aa4388->pParentCell, nullptr) >= DAT_142cbb420)
        return false;

    SIT_SLEEP_STATE v5 = apActor->ActorState.DoGetSitSleepState();
    switch (v5)
    {
    case SIT_SLEEP_NORMAL:
    case SIT_SLEEP_IS_SITTING:
    case SIT_SLEEP_IS_SLEEPING:
        break;
    default:
        return false;
    }

    AIProcess* pCurrentProcess = DAT_145aa4388->pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        BSPointerHandle handle;
        const BSPointerHandle* pHandle = FUN_140e75370(pCurrentProcess, &handle);
        BSPointerHandleSmartPointer<TESObjectREFR> spfurn;
        spfurn.m_pObject = nullptr;
        FUN_14000ac90(pHandle, &spfurn);
        TESObjectREFR* m_pObject = spfurn.m_pObject;
        if (m_pObject != nullptr)
        {
            if (FUN_1403151f0(m_pObject->data.pObjectReference, m_pObject))
            {
                BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
                if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                    refObj->DeleteThis();
                return false;
            }
            BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                refObj->DeleteThis();
        }
    }

    return true;
}
}   // namespace f4m_140e3c770

// @f4 0x140e3c8f0
namespace f4m_140e3c8f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x55a.  src: reasoned name
struct Part {
    char unknown000[0x55a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e3c8f0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e3c8f0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e3c8f0

// @f4 0x140e3c910
namespace f4m_140e3c910 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e3c910(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x55a] = v; }
}   // namespace f4m_140e3c910

// @f4 0x140e3c930
namespace f4m_140e3c930 {
struct Cls_140e3c930 {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

struct Vec3_140e3c930 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

extern "C" void FUN_140e3c930(Cls_140e3c930* self, uint32_t flag, Vec3_140e3c930* src)
{
    uint8_t* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    uint32_t x = src->x;
    if (flag != 0) {
        *reinterpret_cast<uint32_t*>(p + 0x3ac) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3b0) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3b4) = src->z;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3b8) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3bc) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3c0) = src->z;
    }
}
}   // namespace f4m_140e3c930

// @f4 0x140e3c990
namespace f4m_140e3c990 {
extern unsigned char DAT_145c08da0[];

uint64_t FUN_140e3c990(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return (value1 + 0x3ac);
        }
        return (value1 + 0x3b8);
    }
    return reinterpret_cast<uintptr_t>(DAT_145c08da0);
}
}   // namespace f4m_140e3c990

// @f4 0x140e3caf0
namespace f4m_140e3caf0 {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x3C4];
    BSPointerHandle<TESObjectREFR> lastGreeted;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetLastGreeted(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetLastGreeted(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->lastGreeted = handle;
    }
}
}   // namespace f4m_140e3caf0

// @f4 0x140e3cb10
namespace f4m_140e3cb10 {
struct FUN_140e3cb10_Entry
{
    uint8_t data[8];
};

struct FUN_140e3cb10_Data
{
    uint8_t             unk00[0x3cc];
    FUN_140e3cb10_Entry entries[1]; // 0x3cc
};

extern FUN_140e3cb10_Entry DAT_143841aa8;

// Reasoned: the indexed entry of the data (0x10), or the shared default.
struct FUN_140e3cb10_Object
{
    FUN_140e3cb10_Entry* FUN_140e3cb10(int32_t index) const;

    uint8_t             unk00[0x10];
    FUN_140e3cb10_Data* data; // 0x10
};

FUN_140e3cb10_Entry* FUN_140e3cb10_Object::FUN_140e3cb10(int32_t index) const
{
    if (data)
        return &data->entries[index];
    return &DAT_143841aa8;
}
}   // namespace f4m_140e3cb10

// @f4 0x140e3cb40
namespace f4m_140e3cb40 {
extern "C" {
    void FUN_140e3cb40(void* rcx_ptr, int32_t edx_val, void* r8_ptr);
}

struct FUN_140e3cb40_RCX
{
    uint8_t unk00[0x10];
    void* r9_ptr;
};

extern "C" void FUN_140e3cb40(void* rcx_ptr, int32_t edx_val, void* r8_ptr)
{
    FUN_140e3cb40_RCX* self = (FUN_140e3cb40_RCX*)rcx_ptr;
    void* r9_val = self->r9_ptr;
    if (r9_val != nullptr)
    {
        uint64_t rax_val = *(uint64_t*)r8_ptr;
        int64_t offset = (int64_t)edx_val * 8 + 0x3cc;
        uint64_t* target = (uint64_t*)((uint8_t*)r9_val + offset);
        target[0] = rax_val;
    }
}
}   // namespace f4m_140e3cb40

// @f4 0x140e3cb60
namespace f4m_140e3cb60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x3cc];
    unsigned char m3cc; // +0x3cc
};

extern void* DAT_143841aa8;
void FUN_141ac8110(void*);
unsigned char FUN_141ac8150(void*);
unsigned char FUN_141ac81f0(void*, int);
void FUN_141ac88c0(void*, unsigned char);

void FUN_140e3cb60(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        if ((FUN_141ac81f0((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), apArg2)) != 0)
        {
            if ((FUN_141ac8150((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8))) != 0)
            {
                FUN_141ac8110((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8));
            }
            FUN_141ac88c0((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), 1);
            (*(void**)((uint8_t*)apArg1->m10 + ((__int64)apArg2 * 8) + 0x3cc)) = DAT_143841aa8;
        }
    }
}
}   // namespace f4m_140e3cb60

// @f4 0x140e3cc00
namespace f4m_140e3cc00 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_140e676f0(void* self, uint8_t flag, void* args);

struct Cls_140e3cc00 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void FUN_140e3cc00(Cls_140e3cc00* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (!FUN_141ac81f0(static_cast<uint8_t*>(p) + 0x3D4)) {
            struct {
                void* a;
                void* b;
            } args;
            args.a = self;
            args.b = &arg;
            FUN_140e676f0(self, 0x22, &args);
        }
    }
}
}   // namespace f4m_140e3cc00

// @f4 0x140e3cc50
namespace f4m_140e3cc50 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset579(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1401]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e3cc50

// @f4 0x140e3cc70
namespace f4m_140e3cc70 {
// The part's setting at +0x579.  src: reasoned name
struct Part {
    char unknown000[0x579];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3cc70();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e3cc70()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e3cc70

// @f4 0x140e3cc90
namespace f4m_140e3cc90 {
// name: ref handle with null-handle default

extern uint32_t DAT_1438cce04;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when the member is null)
uint32_t* AIProcess_GetHighRefHandle_140e3cc90(void* self, uint32_t* out)
{
    char* member = *(char**)((char*)self + 0x10);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)(member + 0x178);
    } else {
        value = &DAT_1438cce04;
    }
    *out = *value;
    return out;
}
}   // namespace f4m_140e3cc90

// @f4 0x140e3ccc0
namespace f4m_140e3ccc0 {
extern float DAT_143794d98;

void FUN_140e3ccc0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = DAT_143794d98;
        *reinterpret_cast<float*>(value1 + 0x4ac) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value5 + 0x178) = value4;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value7 + 0x590) = static_cast<uint8_t>(arg3);
    }
}
}   // namespace f4m_140e3ccc0

// @f4 0x140e3ce00
namespace f4m_140e3ce00 {
extern float DAT_14371b888;

void FUN_140e3ce00(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = DAT_14371b888;
        *reinterpret_cast<float*>(value1 + 0x48c) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<float*>(value4 + 0x488) = arg2;
    }
}
}   // namespace f4m_140e3ce00

// @f4 0x140e3ce30
namespace f4m_140e3ce30 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset488(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[290];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ce30

// @f4 0x140e3ce50
namespace f4m_140e3ce50 {
// The part's setting at +0x4cc.  src: reasoned name
struct Part {
    char unknown000[0x4cc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3ce50();
};

// Sets the part's setting to 3212836864, if there is a part.
void Owner::FUN_140e3ce50()
{
    if (part)
        part->setting = 3212836864;
}
}   // namespace f4m_140e3ce50

// @f4 0x140e3ce70
namespace f4m_140e3ce70 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3DC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[247];
    }
    return 0.0f;
}
}   // namespace f4m_140e3ce70

// @f4 0x140e3ce90
namespace f4m_140e3ce90 {
// FUN_140e3ce90: sets the float at +0x3DC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3ce90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint32_t unk3D8;  // 3D8
    float    value;  // 3DC
};

struct Object_140e3ce90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3ce90* inner;  // 10

    void FUN_140e3ce90(float a_value);
};

void Object_140e3ce90::FUN_140e3ce90(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3ce90

// @f4 0x140e3ceb0
namespace f4m_140e3ceb0 {
// The part's value at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e3ceb0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e3ceb0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3ceb0

// @f4 0x140e3ced0
namespace f4m_140e3ced0 {
// The part's setting at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3ced0(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e3ced0(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3ced0

// @f4 0x140e3cef0
namespace f4m_140e3cef0 {
// The part's value at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e3cef0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e3cef0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e3cef0

// @f4 0x140e3cf10
namespace f4m_140e3cf10 {
// The part's setting at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e3cf10(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e3cf10(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e3cf10

// @f4 0x140e3cf30
namespace f4m_140e3cf30 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3E0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[248];
    }
    return 0.0f;
}
}   // namespace f4m_140e3cf30

// @f4 0x140e3cf50
namespace f4m_140e3cf50 {
// FUN_140e3cf50: sets the float at +0x3E0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3cf50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    float    value;  // 3E0
};

struct Object_140e3cf50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3cf50* inner;  // 10

    void FUN_140e3cf50(float a_value);
};

void Object_140e3cf50::FUN_140e3cf50(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3cf50

// @f4 0x140e3cf70
namespace f4m_140e3cf70 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F4(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[253];
    }
    return 0.0f;
}
}   // namespace f4m_140e3cf70

// @f4 0x140e3cf90
namespace f4m_140e3cf90 {
// FUN_140e3cf90: sets the float at +0x3F4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e3cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint32_t unk3F0;  // 3F0
    float    value;  // 3F4
};

struct Object_140e3cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e3cf90* inner;  // 10

    void FUN_140e3cf90(float a_value);
};

void Object_140e3cf90::FUN_140e3cf90(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e3cf90
