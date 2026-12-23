// src/f4staging/f4blk_140fe0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140fe3760
namespace f4m_140fe3760 {
class NiAVObject;
class VATSCommand;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class ProjectileBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D();
    uint8_t pad08[0x18];
};

class Projectile : public ProjectileBase, public NiRefObject {
public:
    uint8_t pad30[0x260 - 0x30];
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    uint8_t pad00[0x130];
    uint32_t uiFlags130;
};

class BGSCameraShot {
public:
    void SetCameraLocation(NiAVObject* apObject);
    void SetCameraTarget(NiAVObject* apObject);
    uint8_t pad00[0x60];
    int iField60;
    int iLocationMode;
    int iTargetMode;
    uint8_t pad6c[0x88 - 0x6c];
    float fField88;
};

enum ATTACK_STATE_ENUM { ATTACK_STATE_0 };

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(const VATSCommand& arCommand, ATTACK_STATE_ENUM aeState,
        const NiPointer<Projectile>& aspFirst, const NiPointer<Projectile>& aspLast);
    uint8_t pad00[0x18];
    BGSCameraShot* pShot;
    int iField20[4];
    int iField30;
    uint8_t pad34[0x4c - 0x34];
    float fField4c;
    uint8_t pad50[0x68 - 0x50];
    bool bField68;
    uint8_t pad69[2];
    bool bField6b;
};

struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {};

class VATS {
public:
    void SetFirstProjectile(const NiPointer<Projectile>& aspProjectile);

    uint8_t pad00[0x28];
    VATSCommandArray CommandsA;
    uint8_t pad40[0x48 - 0x40];
    VATSCameraContext* rCameraContext;
    uint8_t pad50[0x58 - 0x50];
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    uint8_t pad68[0x98 - 0x68];
    NiPointer<Actor> spVATSAttacker;
    uint8_t pada0[0xc8 - 0xa0];
    bool bProjectileNearTarget;
};

// src: PC_PDB_2019 0x140fe3760
void VATS::SetFirstProjectile(const NiPointer<Projectile>& aspProjectile)
{
    if (aspProjectile.m_pObject && (aspProjectile.m_pObject->uiFlags & 1))
        return;

    Projectile* pOld = spFirstProjectile.m_pObject;
    uint64_t ullFlags = 0;
    if (pOld)
        ullFlags = pOld->uiFlags;
    if (pOld && ((uint8_t)(ullFlags >> 31) & 1)) {
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot && !(0.0f >= pShot->fField88))
            bProjectileNearTarget = true;
    }

    Projectile* pNew = aspProjectile.m_pObject;
    if (pOld != pNew) {
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        spFirstProjectile.m_pObject = pNew;
        if (pOld) {
            NiRefObject* pRef = pOld;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }

    if (rCameraContext->pShot) {
        if (rCameraContext->pShot->iLocationMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraLocation(aspProjectile.m_pObject->Get3D());
            else
                rCameraContext->pShot->SetCameraLocation(0);
        }
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot->iTargetMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraTarget(aspProjectile.m_pObject->Get3D());
            else
                pShot->SetCameraTarget(0);
        }
    if (CommandsA.size && spVATSAttacker.m_pObject) {
        VATSCommand* const* pCommands = (VATSCommand* const*)CommandsA.data;
        rCameraContext->UpdateCurrentCameraAction(**pCommands,
            (ATTACK_STATE_ENUM)((spVATSAttacker.m_pObject->uiFlags130 >> 25) & 7),
            spFirstProjectile, spLastProjectile);
    }

    if (aspProjectile.m_pObject) {
        VATSCameraContext* pContext = rCameraContext;
        if (pContext->iField30 > pContext->pShot->iField60) {
            if (0.0f >= pContext->fField4c || pContext->bField6b)
                pContext->bField68 = true;
        }
    }
    }
}
}   // namespace f4m_140fe3760

// @f4 0x140fe38f0
namespace f4m_140fe38f0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x60.
struct ReferenceHolder180 {
    char unk000[0x60];
    HandleTargetReference* reference;  // 60
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void FUN_140fe38f0(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fe38f0

// @f4 0x140fe3940
namespace f4m_140fe3940 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}

    float x;
    float y;
    float z;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSCameraShot {
public:
    void Update(float afTime, NiPoint3 aTargetLocation);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    int iUnknown60;
    int iUnknown64;
    int iUnknown68;
    unsigned int uiUnknown6C;
};

class PlayerCamera {
public:
    void UpdateCamera();
};

class VATSCameraContext {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    BGSCameraShot* pShotUnknown18;
};

class Projectile;

// PlayerCamera singleton instance (pinstanceS).
extern PlayerCamera* DAT_1458ceb28;
// NiPoint3 global, initialized data: { FLT_MAX, FLT_MAX, FLT_MAX }.
extern NiPoint3 DAT_1438487e0;

class VATS {
public:
    virtual void VirtualSlot00();

    void UpdateFollowCameraLocation(Projectile* apProjectile);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    int eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    void* pMeleeAttack;
    void* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    void* spVATSTarget;
    void* spVATSAttacker;
    void* spStranger;
    void* spPredictionProjectile;
    void* spReloadCommand;
    void* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe3940
void VATS::UpdateFollowCameraLocation(Projectile* apProjectile) {
    BGSCameraShot* pShot = rCameraContext.pShotUnknown18;
    if (pShot && pShot->iUnknown64 == 1 && (pShot->uiUnknown6C & 1)) {
        const NiPointer<Projectile>& spProjectile = spFirstProjectile ? spFirstProjectile : spLastProjectile;
        if (spProjectile && spProjectile == apProjectile) {
            pShot->Update(fVATSPlaybackTimer, DAT_1438487e0);
            DAT_1458ceb28->UpdateCamera();
        }
    }
}
}   // namespace f4m_140fe3940

// @f4 0x140fe39e0
namespace f4m_140fe39e0 {
// FUN_140fe39e0: set qword at the object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then qword store (Q4).
void FUN_140fe39e0(void* self, long long v) {
    void* inner = *(void**)((char*)self + 0x48);
    *(long long*)inner = v;
}
}   // namespace f4m_140fe39e0

// @f4 0x140fe3da0
namespace f4m_140fe3da0 {
// A form with its type byte at 0x1a (0x41 = actor).
struct Form_140fe3da0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

extern Form_140fe3da0* DAT_1459d6fd0; // the player

struct Object_140fe3da0;
void FUN_140fe3ab0(Object_140fe3da0* object, Form_140fe3da0* form);
void FUN_140fe3c00(Object_140fe3da0* object, Form_140fe3da0* form);

struct Object_140fe3da0
{
    void FUN_140fe3da0(Form_140fe3da0* form);

    uint8_t         unk00[0xa0];
    Form_140fe3da0* target; // 0xa0
};

// Takes the first path for the player or this object's target actor, the second for everything else.
void Object_140fe3da0::FUN_140fe3da0(Form_140fe3da0* form)
{
    if (form)
    {
        Form_140fe3da0* actor = form->formType == 0x41 ? form : NULL;
        if (actor && (actor == DAT_1459d6fd0 || (target && actor == target)))
        {
            FUN_140fe3ab0(this, form);
            return;
        }
    }
    FUN_140fe3c00(this, form);
}
}   // namespace f4m_140fe3da0

// @f4 0x140fe3de0
namespace f4m_140fe3de0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Holds the spin lock for its scope.
struct BSAutoLock_140fe3de0
{
    explicit BSAutoLock_140fe3de0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140fe3de0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item_140fe3de0
{
    volatile long refCount;     // 0x00
};

void FUN_1402bfcd0(Item_140fe3de0* item) throw();      // releases a reference

struct ItemPtr_140fe3de0
{
    ItemPtr_140fe3de0() throw() : ptr(0) {}
    ~ItemPtr_140fe3de0() throw() { FUN_1402bfcd0(ptr); }

    void Set(Item_140fe3de0* item) throw()
    {
        Item_140fe3de0* old = ptr;
        ptr = item;
        if (item)
            _InterlockedIncrement(&item->refCount);
        FUN_1402bfcd0(old);
    }

    Item_140fe3de0* ptr;
};

class NiRefObject_140fe3de0
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Holder_140fe3de0
{
    char pad00[0x10];
    NiRefObject_140fe3de0* object;  // 0x10

    void Clear() throw()
    {
        NiRefObject_140fe3de0* o = object;
        if (o)
        {
            object = 0;
            if (AtomicDecrement(&o->refCount) == 0)
                o->DeleteThis();
        }
    }
};

struct ItemArray_140fe3de0
{
    Item_140fe3de0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void Clear() throw();
};

void FUN_140fe85b0(Item_140fe3de0* item, void* target) throw();
void FUN_140febcb0(ItemArray_140fe3de0* array, uint32_t first, uint32_t count) throw();

inline void ItemArray_140fe3de0::Clear() throw()
{
    if (data)
    {
        FUN_140febcb0(this, 0, size);
        size = 0;
    }
}

struct Queue_140fe3de0
{
    char pad00[0x28];
    ItemArray_140fe3de0 items;      // 0x28
    char pad40[0x30];
    void* pending;                  // 0x70
    char pad78[0x20];
    void* target;                   // 0x98
    char pada0[0x10];
    Holder_140fe3de0* holderB;      // 0xb0
    Holder_140fe3de0* holderA;      // 0xb8
    char padc0[0x10];
    BSSpinLock lock;                // 0xd0

    void FUN_140fe3de0();
};

void Queue_140fe3de0::FUN_140fe3de0()
{
    ItemPtr_140fe3de0 first;
    bool hasFirst;
    {
        BSAutoLock_140fe3de0 guard(&lock);
        if (items.size != 0)
        {
            Item_140fe3de0* item = items.data[0];
            if (item)
                first.Set(item);
        }
        hasFirst = first.ptr != 0;
    }
    if (hasFirst && target)
        FUN_140fe85b0(first.ptr, target);
    if (pending)
        pending = 0;
    if (holderA)
        holderA->Clear();
    if (holderB)
        holderB->Clear();
    items.Clear();
}
}   // namespace f4m_140fe3de0

// @f4 0x140fe3f80
namespace f4m_140fe3f80 {
struct Inner140fe3f80 {
    void* f00;
    void* f08;
    void* f10;
    void* value;
};

struct Self140fe3f80 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40;
    Inner140fe3f80* inner;
};

// src: reasoned — returns a pointer held by a sub-object
void* FUN_140fe3f80(Self140fe3f80* self)
{
    return self->inner->value;
}
}   // namespace f4m_140fe3f80

// @f4 0x140fe3f90
namespace f4m_140fe3f90 {
struct Inner_140fe3f90
{
    uint8_t unk00[0x48];
    float value; // 0x48
};

struct Object_140fe3f90
{
    float FUN_140fe3f90() const;

    uint8_t unk00[0x48];
    Inner_140fe3f90* inner; // 0x48
};

// Returns the inner object's value.
float Object_140fe3f90::FUN_140fe3f90() const
{
    return inner->value;
}
}   // namespace f4m_140fe3f90

// @f4 0x140fe3fa0
namespace f4m_140fe3fa0 {
struct Inner_140fe3fa0
{
    uint8_t unk00[0x4C];
    float value; // 0x4C
};

struct Object_140fe3fa0
{
    float FUN_140fe3fa0() const;

    uint8_t unk00[0x48];
    Inner_140fe3fa0* inner; // 0x48
};

// Returns the inner object's value.
float Object_140fe3fa0::FUN_140fe3fa0() const
{
    return inner->value;
}
}   // namespace f4m_140fe3fa0
