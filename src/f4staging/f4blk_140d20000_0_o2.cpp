// src/f4staging/f4blk_140d20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d20090
namespace f4m_140d20090 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140d20090(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d20090

// @f4 0x140d200e0
namespace f4m_140d200e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d200e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d200e0

// @f4 0x140d204a0
namespace f4m_140d204a0 {
extern void* DAT_145a6ad70;
void FUN_140fa9d90(void*, void*);

void FUN_140d204a0(void* apArg1)
{
    FUN_140fa9d90(DAT_145a6ad70, apArg1);
}
}   // namespace f4m_140d204a0

// @f4 0x140d20770
namespace f4m_140d20770 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;
class Projectile;
class BGSProjectile;
class MagicItem;
class TESObjectWEAP;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;

// src: PC_PDB_2019
class Explosion
{
public:
    virtual ~Explosion();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad008[0x600 - 0x008];
};

struct BeamProjectileImpactEvent;

// src: PC_PDB_2019
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
struct BGSObjectInstanceT
{
    T* pObject;                 // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019
namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
    };
}

// src: PC_PDB_2019
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 NextProjectileOrigin;                                  // 608
    BSTArray<ActorHandle, BSTArrayHeapAllocator> hPastTargetsA;     // 618
    ActorHandle hCurrentTarget;                                     // 630
    ProjectileHandle hProjectile;                                   // 634
    BGSProjectile* pOriginalProjectileBase;                         // 638
    MagicItem* pSpell;                                              // 640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                 // 648
    MagicSystem::CastingSource eCastingSource;                      // 658
    float fTimer;                                                   // 65c
    float fEffectiveness;                                           // 660
    float fProjectilePower;                                         // 664
    bool bWaiting;                                                  // 668
};

// src: PC_PDB_2019 0x140d20770
void ChainExplosion::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5d);
    Explosion::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveness, sizeof(fEffectiveness), sizeof(fEffectiveness));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&bWaiting, sizeof(bWaiting), sizeof(bWaiting));
    apLoadGameBuffer->LoadDataEndian(&fProjectilePower, sizeof(fProjectilePower), sizeof(fProjectilePower));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
    apLoadGameBuffer->LoadFormID(hProjectile);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<ActorHandle, BSTArrayHeapAllocator>& targets = hPastTargetsA;
    targets.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apLoadGameBuffer->LoadFormID(targets[i]);
    scope.Restore();
}
}   // namespace f4m_140d20770

// @f4 0x140d208a0
namespace f4m_140d208a0 {
void FUN_140facd20();

void FUN_140d208a0(void)
{
    FUN_140facd20();
    return;
}
}   // namespace f4m_140d208a0

// @f4 0x140d208b0
namespace f4m_140d208b0 {
void FUN_140facd70();

void FUN_140d208b0(void)
{
    FUN_140facd70();
    return;
}
}   // namespace f4m_140d208b0

// @f4 0x140d208c0
namespace f4m_140d208c0 {
extern unsigned DAT_1467347b4;  // _tls_index  // src: PDB 1.10.155
extern unsigned DAT_1438cce04;  // BSUntypedPointerHandle<21,5>::hNull.iBits  // src: PDB 1.10.155

// Thread-local marker at .tls + 0x9c0: the load state of the form being reverted.  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

class BGSLoadFormBuffer;

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>: the actors this explosion already hit.
// src: PDB 1.10.155
struct PastTargetArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Deallocate() { allocator.Deallocate(); }
};

// ChainExplosion, virtual function slot 21.  // src: RTTI
struct ChainExplosion
{
    char pad_0000[0x618];                  // Explosion base object
    PastTargetArray hPastTargetsA;         // 0x618
    unsigned int hCurrentTarget;           // 0x630
    unsigned int hProjectile;              // 0x634
    char pad_0638[0x65c - 0x638];
    float fTimer;                          // 0x65c
    float fEffectiveness;                  // 0x660
    float fProjectilePower;                // 0x664
    bool bWaiting;                         // 0x668

    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);  // ChainExplosion::Revert  // src: PDB 1.10.155
};

// Remembers the thread-local revert marker and sets the new one.  // src: reasoned
struct RevertState
{
    int saved;

    RevertState(int aState) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aState; }
};

void FUN_140facda0(ChainExplosion* apThis, BGSLoadFormBuffer* apLoadGameBuffer);  // Explosion::Revert  // src: PDB 1.10.155

// ChainExplosion::Revert  // src: PDB 1.10.155
void ChainExplosion::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    PastTargetArray* pTargets = &hPastTargetsA;
    RevertState state(0x5d);

    FUN_140facda0(this, apLoadGameBuffer);

    if (pTargets->allocator.data != nullptr)
    {
        pTargets->Deallocate();
        pTargets->base.size = 0;
    }

    unsigned int& rTarget = hCurrentTarget;
    unsigned int& rProjectile = hProjectile;
    rTarget = DAT_1438cce04;
    rProjectile = DAT_1438cce04;
    fTimer = 0.0f;
    fEffectiveness = 1.0f;
    fProjectilePower = 1.0f;
    bWaiting = false;

    DAT_146a8c9c0 = state.saved;
}
}   // namespace f4m_140d208c0

// @f4 0x140d20ab0
namespace f4m_140d20ab0 {
class ChainExplosion;

// src: RTTI (slot 200 of ChainExplosion's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140d20ab0(ChainExplosion* object)
{
}
}   // namespace f4m_140d20ab0

// @f4 0x140d20e50
namespace f4m_140d20e50 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

// One reference the tracker follows.  src: reasoned name
struct ObjectReference {
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

extern uint32_t DAT_1438cce04;
void FUN_1400229c0(uint32_t* handle, ObjectReference* reference);

// Remembers the references it is handed, one handle each.  src: reasoned name
class ReferenceTracker {
public:
    uint8_t unk0000[0x618];   // 0x000, fields this function does not touch
    HandleArray handles;      // 0x618
    uint32_t currentHandle;   // 0x630
};

void FUN_140d20e50(ReferenceTracker* tracker, ObjectReference* reference)
{
    uint32_t handle;
    if (reference != 0 && (reference->handleBits & 0x3FF) == 0)
        handle = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_1400229c0(&resolved, reference);
        handle = resolved;
    }

    tracker->currentHandle = handle;
    if (handle != DAT_1438cce04)
    {
        HandleArray* array = &tracker->handles;
        HeapAllocatorFunctor allocator(array);
        uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(array->data) + index;
            if (slot)
                *slot = tracker->currentHandle;
        }
    }
}
}   // namespace f4m_140d20e50
