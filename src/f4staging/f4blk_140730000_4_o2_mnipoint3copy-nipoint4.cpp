// src/f4staging/f4blk_140730000_4_o2_mnipoint3copy-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <DirectXMath.h>

// @f4 0x140734770
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140734770 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class BGSImpactData;
class BGSDecalEmitter;
class ProcessLists;

// src: PC_PDB_2019 0x140734770
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
};

class NiObjectNET : public NiRefObject
{
public:
    BSFixedString m_kName;
    void* m_pkControllers;
    void* m_pkExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BSModelDB
{
    struct DBTraits
    {
        // src: inferred from model request arguments
        struct ArgsType
        {
            void* processor;
            unsigned char flags : 6;

            ArgsType() : processor(0), flags(0x3d) {}
        };
    };
}

namespace BSResource
{
    enum ErrorCode { kNone = 0, kBusy = 6 };

    struct EntryBase {};
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase*);
    };

    template<class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template<class T, class Args> class Entry : public EntryBase {};
    template<class T> class EntryQueue
    {
    public:
        void Push(T*);
        BSSpinLock lock;
        T* head;
        T* tail;
    };

    template<class Traits> class EntryDB;
    typedef EntryDB<BSModelDB::DBTraits> ModelDB;
    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

    // src: inferred from the stream queue capacities and the model release queue layout
    template<class Traits> class EntryDB
    {
    public:
        struct StreamRequest
        {
            StreamRequest* parent;
            StreamRequest* left;
            StreamRequest* right;
            ModelEntry* entry;
            BSFixedString name;
            typename Traits::ArgsType args;
            uint64_t priority;
            uint64_t key;
            void* stream;
            void* callback;
            void* context;
            StreamRequest* next;
        };
        struct RequestQueue
        {
            __declspec(align(64)) uint64_t head;
            __declspec(align(64)) uint64_t tail;
            __declspec(align(64)) StreamRequest* slots[8192];
        };

        EntryQueue<ModelEntry> cache[64];
        RequestQueue pending;
        RequestQueue available;
        StreamRequest requests[4096];
        EntryQueue<ModelEntry> releaseQueue[512];
        // Q14: Shared release queue index. The producer updates it with an interlocked operation.
        volatile unsigned int releaseIndex;

        __forceinline void Release(ModelEntry*& entry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            {
                const unsigned int index = releaseIndex + 511u;
                releaseQueue[static_cast<size_t>(index) & 511].Push(entry);
            }
        }
    };

    extern "C" ModelDB* DAT_1458cd0a0;

    template<class T, class DB> class RHandleType
    {
    public:
        __forceinline void Release()
        {
            if (entry)
                DAT_1458cd0a0->Release(entry);
        }
        T* entry;
    };

    template<class T, class DB>
    void Replicate(RHandleType<T, DB>& dest, const RHandleType<T, DB>& source);
}

namespace BSModelDB
{
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    BSResource::ErrorCode Request(const char*, ModelHandle&, const DBTraits::ArgsType&, unsigned int);
}

// src: inferred from the task constructor, reference counting and virtual destructor
enum IO_TASK_PRIORITY { kParticlePriority = 1 };
class IOTask;
struct IOTaskVirtuals
{
    void (*Destroy)(IOTask*, unsigned int);
};

extern "C" const IOTaskVirtuals DAT_142cfda98;
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY, bool) throw(); // Q14: nonthrowing allocation path
    const IOTaskVirtuals* virtuals;
    __forceinline void IncRefCount() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!count)
            virtuals->Destroy(this, 1);
    }

    IOTask* next;
    IOTask* previous;
    void* owner;
    uint64_t key;
    uint64_t queueTime;
    long refCount;
    unsigned int state;
    IO_TASK_PRIORITY priority;
    bool queued;
};

class BGSParticleObjectCloneTask : public IOTask
{
public:
    // Q14: Keep the handle transfer and clone initialization in construction order.
    __forceinline BGSParticleObjectCloneTask(BSModelDB::ModelHandle& handle, unsigned int flags) throw()
        : IOTask(kParticlePriority, true)
    {
        BSResource::ModelEntry* entry = handle.entry;
        IOTask* task = this;
        task->virtuals = &DAT_142cfda98;
        BSModelDB::ModelHandle& destination = model;
        destination.entry = entry;
        uiFlags = flags;
        pClone = 0;
        handle.entry = 0;
        status = 0;
    }

    BSModelDB::ModelHandle model;
    unsigned int uiFlags;
    NiAVObject* pClone;
    unsigned int status;
};

// src: inferred from the base constructor at 0x14072e570 and Update at 0x14072e620
class BSTempEffect : public NiRefObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

struct BSSoundHandle
{
    unsigned int id;
    unsigned int state;
};

// src: PC_PDB_2019 0x140734770
class BSTempEffectParticle : public BSTempEffect
{
protected:
    BSTempEffectParticle(TESObjectCELL*, float, BSModelDB::ModelHandle&, NiAVObject*,
                         const NiMatrix3&, const NiPoint3&, float, unsigned int) throw(); // Q14: nonthrowing allocation path
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime,
        const char* apParticleFilename, const NiMatrix3& aRotation, const NiPoint3& aPosition,
        float afScale, unsigned int auiFlags, NiAVObject* apFollowObject);
    bool CheckAttachParticleObject();

    __forceinline void CreateCloneTask(BSModelDB::ModelHandle& hrpl, unsigned int flags)
    {
        spCloneTask = new BGSParticleObjectCloneTask(hrpl, flags);
    }

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    BSModelDB::ModelHandle ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    BSSoundHandle Sound1;
    BSSoundHandle Sound2;
};

static_assert(sizeof(BSTempEffect) == 0x30, "base effect layout");
static_assert(offsetof(BSTempEffect, fLifetime) == 0x10, "effect lifetime");
static_assert(offsetof(BSTempEffect, pCell) == 0x18, "effect cell");
static_assert(offsetof(BSTempEffect, fAge) == 0x20, "effect age");
static_assert(offsetof(BSTempEffect, uiEffectID) == 0x28, "effect id");
static_assert(sizeof(BSTempEffectParticle) == 0x100, "particle allocation");
static_assert(offsetof(BSTempEffectParticle, Rotation) == 0x50, "particle rotation");
static_assert(offsetof(BSTempEffectParticle, Position) == 0x80, "particle position");
static_assert(offsetof(BSTempEffectParticle, fScale) == 0x8c, "particle scale");
static_assert(offsetof(BSTempEffectParticle, kFollowOffset) == 0xa0, "follow offset");
static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "cell state");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(offsetof(BSResource::ModelDB, releaseIndex) == 0x8b700, "model release index");

extern "C" ProcessLists* DAT_1458cee98;
// src: tail call to TaskQueueInterface::QueueAddTempEffect at 0x140d5d4b0
extern "C" void FUN_140f0d920(ProcessLists*, BSTempEffect*);
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

// src: inferred from the scoped change of memory context
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(unsigned int context) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    void Restore() { DAT_146a8c9c0 = saved; }
    unsigned int saved;
};


static inline __m128 TransformOffset(__m128 x, __m128 y, __m128 z, __m128 v)
{
    // Q14: Bind the Y and X broadcasts and compute the Z product before combining the three terms.
    const __m128& ny = _mm_shuffle_ps(v, v, 0x55);
    const __m128& nx = _mm_shuffle_ps(v, v, 0);
    const __m128 nz = _mm_shuffle_ps(v, v, 0xaa);
    const __m128& zProduct = _mm_mul_ps(z, nz);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, ny), _mm_mul_ps(x, nx)), zProduct);
}

// src: PC_PDB_2019 0x14000ae10 NiTransform::Invert as inlined in Spawn
static inline void InvertFollowTransform(const NiTransform& world, NiTransform& kDest)
{
    // Q14: Keep the inverse translation and reciprocal scale in the same vector.
    const __m128 row0 = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    const __m128 row1 = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    const __m128 row2 = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    const __m128 zxy = _mm_shuffle_ps(row2, DirectX::g_XMIdentityR3.v, 0x44);
    const __m128 xy = _mm_shuffle_ps(row0, row1, 0x44);
    // Q14: Hold the high pair by reference and form X before Y.
    const __m128& zw = _mm_shuffle_ps(row0, row1, 0xee);
    const __m128 zzw = _mm_shuffle_ps(row2, DirectX::g_XMIdentityR3.v, 0xee);
    const __m128 translate = _mm_load_ps(&world.m_Translate.x);
    const __m128 x = _mm_shuffle_ps(xy, zxy, 0x88);
    const __m128 y = _mm_shuffle_ps(xy, zxy, 0xdd);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, x);
    const __m128 z = _mm_shuffle_ps(zw, zzw, 0x88);
    const __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translate, translate, 0xff));
    const __m128 neg = _mm_sub_ps(_mm_setzero_ps(), translate);
    // Q14: Store Z before the offset calculation and Y immediately after it.
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, z);
    const __m128 transformed = TransformOffset(x, y, z, neg);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, y);
    __m128 offset = _mm_mul_ps(transformed, scale);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, scale);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    _mm_store_ps(&kDest.m_Translate.x, offset);
}

// src: PC_PDB_2019 0x140734770
BSTempEffectParticle* BSTempEffectParticle::Spawn(TESObjectCELL* apCell, float afLifetime,
    const char* apParticleFilename, const NiMatrix3& aRotation, const NiPoint3& aPosition,
    float afScale, unsigned int auiFlags, NiAVObject* apFollowObject)
{
    BSTempEffectParticle* particle = 0;
    if (apCell && apCell->cCellState == 8 && apParticleFilename && *apParticleFilename)
    {
        ScopedMemoryContext context(0x3e);
        BSModelDB::ModelHandle hrpl;
        BSModelDB::ModelHandle hmodel;
        hmodel.entry = 0;
        BSModelDB::DBTraits::ArgsType argstype;
        BSResource::ErrorCode result = BSModelDB::Request(apParticleFilename, hmodel, argstype, 1);
        // A pending request can still start a clone task.
        if (result == BSResource::kBusy || result == BSResource::kNone)
        {
            hrpl.entry = 0;
            BSResource::Replicate(hrpl, hmodel);
            particle = new BSTempEffectParticle(apCell, afLifetime, hmodel, apFollowObject,
                aRotation, aPosition, afScale, auiFlags);
            particle->CreateCloneTask(hrpl, auiFlags);
            // Queue the effect even when immediate attachment fails.
            particle->CheckAttachParticleObject();
            FUN_140f0d920(DAT_1458cee98, particle);
            hrpl.Release();
            if (apFollowObject)
            {
                // Q14: Keep all four position and scale values live across the row copies.
                NiTransform followTransform;
                followTransform.m_fScale = 1.0f;
                NiTransform particleTransform;
                NiTransform pose;
                pose.m_fScale = particle->fScale;
                pose.m_Translate = particle->Position;
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[0].m_pt));
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[1].m_pt));
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[2].m_pt));
                particleTransform.m_Translate = pose.m_Translate;
                particleTransform.m_fScale = pose.m_fScale;
                NiTransform followTransInvert;
                followTransInvert.m_fScale = 1.0f;
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[0].m_pt));
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[1].m_pt));
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[2].m_pt));
                _mm_store_ps(&followTransform.m_Translate.x, _mm_load_ps(&apFollowObject->m_kWorld.m_Translate.x));
                InvertFollowTransform(followTransform, followTransInvert);
                particle->kFollowOffset = followTransInvert * particleTransform;
            }
        }
        BSResource::ModelEntry* entry = hmodel.entry;
        if (entry)
            BSResource::DAT_1458cd0a0->Release(entry);
        context.Restore();
    }
    return particle;
}
}   // namespace f4m_140734770
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
