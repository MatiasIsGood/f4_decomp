// src/f4staging/f4blk_140c70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x140c7b030
namespace f4m_140c7b030 {
struct Form_140c7b030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c7b030
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140c7b030** form);

struct Functor_140c7b030
{
    const uint8_t* formType;
    Collector_140c7b030** collector;

    uint32_t operator()(Form_140c7b030** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140c7b030(Functor_140c7b030* self, Form_140c7b030** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c7b030

// @f4 0x140c7b080
namespace f4m_140c7b080 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x98];
	unsigned char ua0;
	unsigned char ua1;
};

extern void* DAT_142d31408[];
void FUN_140c57fe0();

Object* FUN_140c7b080(Object* apThis, void*, void*, void*, unsigned char auiArg4)
{
	FUN_140c57fe0();
	apThis->pVtable = DAT_142d31408;
	apThis->ua0 = 1;
	apThis->ua1 = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}
}   // namespace f4m_140c7b080

// @f4 0x140c7b0d0
namespace f4m_140c7b0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ReanimateEffect;

void FUN_140c58020(ReanimateEffect* object);  // ReanimateEffect's destructor

// src: RTTI (slot 0 of ReanimateEffect's vtable, .?AVReanimateEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReanimateEffect* object, unsigned int flags)
{
    FUN_140c58020(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7b0d0

// @f4 0x140c7b130
namespace f4m_140c7b130 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_140c6cc60(unsigned __int64);
unsigned char FUN_140c73b00(unsigned __int64);
unsigned short FUN_140d79e90(unsigned __int64);
unsigned char FUN_140c4e230(unsigned int, Object*);

unsigned char FUN_140c7b130(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	if (r0)
	{
	unsigned char r1 = FUN_140c73b00(r0);
	if ((unsigned char)r1)
	{
	unsigned short r2 = FUN_140d79e90(r0);
	unsigned char r3 = FUN_140c4e230((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c7b130

// @f4 0x140c7b190
namespace f4m_140c7b190 {
// ReanimateEffect::Finish  // src: PC_PDB_2019 0x140c7b190

struct Actor;
struct AIProcess;

// The reference-count base carried by handle objects.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void Destroy() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

// The parts of an actor's vtable used here: the death check sits at +0x600.
struct ActorVtbl
{
    char pad000[0x600];
    bool (*IsDead)(Actor* apActor, bool abKilledByScript);
};

// The actor fields touched by this function.  // src: CommonLibF4
struct Actor
{
    ActorVtbl* vtable;           // +0x000
    char pad008[0x18];           // +0x008
    NiRefObject handleRefObject; // +0x020
    char pad030[0x104];          // +0x030
    unsigned int stateFlags;     // +0x134
    char pad138[0x1C8];          // +0x138
    AIProcess* pCurrentProcess;  // +0x300
    char pad308[0x7C];           // +0x308
    unsigned int hMyKiller;      // +0x384
    char pad388[0xB4];           // +0x388
    unsigned int flags;          // +0x43C
};

// The object pointer a handle resolves to.  // src: PDB 1.10.155
struct NiPointerActor
{
    Actor* m_pObject;
};

// How an actor is laid out for an instant ragdoll.  // src: PDB 1.10.155
struct RagdollInstantData
{
    void* pTarget;                           // +0x0
    bool bChangeMotionOnAttachments;         // +0x8
    bool bSetUnlockedBoneConstraintsEnabled; // +0x9
    bool bWarnOnFailure;                     // +0xA
};

// The active-effect fields used here.  // src: PDB 1.10.155
struct ReanimateEffect
{
    char pad000[0x84];           // +0x000
    unsigned int uiFlags;        // +0x084
    char pad088[0x10];           // +0x088
    unsigned int hCommandedActor; // +0x098
    char pad09C[0x4];            // +0x09C
    bool bGettingUp;             // +0x0A0
    bool bPermanent;             // +0x0A1

    void Finish();
};

// The data handler singleton; only its clearing flag is read.  // src: PDB 1.10.155
struct TESDataHandler
{
    char pad000[0x100D];
    bool bClearingData;
};

extern "C"
{
    extern TESDataHandler* DAT_1458cf080;
    void FUN_140023870(unsigned int* apHandle, Actor** appObject);
    void FUN_140c58590(ReanimateEffect* pEffect);
    void FUN_140d70010(Actor* apActor, RagdollInstantData* apData);
    void FUN_140d78330(Actor* apActor, Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    void FUN_140e47c70(AIProcess* pProcess);
}

void ReanimateEffect::Finish()
{
    if (bPermanent)
        return;
    if (DAT_1458cf080->bClearingData)
        return;

    Actor* pPrevAttacker = nullptr;
    unsigned int commandedHandle = hCommandedActor;
    NiPointerActor commandedActor;
    commandedActor.m_pObject = nullptr;
    FUN_140023870(&commandedHandle, &commandedActor.m_pObject);
    Actor* pObject = commandedActor.m_pObject;

    if (pObject != nullptr)
    {
        bool bForceKill = (uiFlags & 0x80000000u) != 0;
        if (bForceKill || pObject->vtable->IsDead(pObject, false))
        {
            if (bGettingUp)
            {
                if (pObject->pCurrentProcess != nullptr)
                    FUN_140e47c70(pObject->pCurrentProcess);
                RagdollInstantData data;
                data.pTarget = nullptr;
                data.bSetUnlockedBoneConstraintsEnabled = true;
                data.bWarnOnFailure = true;
                data.bChangeMotionOnAttachments = true;
                FUN_140d70010(pObject, &data);
            }
        }
        else
        {
            bool bHasKiller = (pObject->flags & 0x80000u) != 0;
            if (bHasKiller)
            {
                unsigned int killerHandle = pObject->hMyKiller;
                NiPointerActor prevAttacker;
                prevAttacker.m_pObject = nullptr;
                FUN_140023870(&killerHandle, &prevAttacker.m_pObject);
                pPrevAttacker = prevAttacker.m_pObject;
                if (pPrevAttacker != nullptr)
                {
                    NiRefObject* pRef = &pPrevAttacker->handleRefObject;
                    if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                        pRef->DeleteThis();
                    pObject = commandedActor.m_pObject;
                }
            }
            FUN_140d78330(pObject, pPrevAttacker, 0.0f, true, false);
        }
        pObject->stateFlags &= 0xfffffffeu;
    }

    FUN_140c58590(this);

    if (pObject != nullptr)
    {
        NiRefObject* pRef = &pObject->handleRefObject;
        if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace f4m_140c7b190

// @f4 0x140c7b310
namespace f4m_140c7b310 {
// src: PC_PDB_2019 0x140c7b310 (ReanimateEffect::Instantiate, Game/Magic/ReanimateEffect.cpp)

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (ActiveEffect, reduced)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory);
};

// src: PC_PDB_2019 (CommandEffect, 160 bytes)
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();

    char unk008[0xa0 - 0x8];
};

// src: PC_PDB_2019 (ReanimateEffect, 168 bytes)
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(false)
    {
    }
    virtual ~ReanimateEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    bool bGettingUp;  // a0
    bool bPermanent;  // a1
};

ActiveEffect* ReanimateEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextScope scope(0x5c);
    return new ReanimateEffect(apCaster, apSpell, apEffect);
}
}   // namespace f4m_140c7b310

// @f4 0x140c7b3e0
namespace f4m_140c7b3e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140c7b3e0
{
    explicit ScopedMemoryContext_140c7b3e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140c7b3e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class Actor;
class MagicItem;
class EffectItem;

// src: RTTI.
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    char pad08[0x98 - 8];
};

// src: RTTI.
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    char pad98[0xa0 - 0x98];
};

// src: RTTI.
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(true) {}
    static ActiveEffect* InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    bool bGettingUp;        // 0xa0
    bool bPermanent;        // 0xa1
};

// src: PC_PDB_2019 0x140c7b3e0
ActiveEffect* ReanimateEffect::InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140c7b3e0 scope(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa8, 0, false);
    return memory ? new (memory) ReanimateEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140c7b3e0

// @f4 0x140c7b4b0
namespace f4m_140c7b4b0 {
// Loads the effect: reads the byte at +0xA0, then loads as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer)
class BGSLoadFormBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);   // reads data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void FUN_140c583a0(BGSLoadFormBuffer* buffer);   // the command effect's own LoadGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void FUN_140c7b4b0(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

void ReanimateEffect::FUN_140c7b4b0(BGSLoadFormBuffer* buffer)
{
    buffer->FUN_140d06e20(&unknown0A0, 1, 1);
    CommandEffect::FUN_140c583a0(buffer);
}
}   // namespace f4m_140c7b4b0

// @f4 0x140c7b510
namespace f4m_140c7b510 {
// Saves the effect: the byte at +0xA0, then as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void FUN_140d0a110(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            FUN_140d0a110(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void FUN_140c58310(BGSSaveFormBuffer* buffer);   // the command effect's own SaveGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void FUN_140c7b510(BGSSaveFormBuffer* buffer);   // SaveGame

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

void ReanimateEffect::FUN_140c7b510(BGSSaveFormBuffer* buffer)
{
    buffer->Write(unknown0A0);
    CommandEffect::FUN_140c58310(buffer);
}
}   // namespace f4m_140c7b510

// @f4 0x140c7b5b0
namespace f4m_140c7b5b0 {
// Whether the effect is dispelled when its target dies: not while the byte at +0xA0 is set, otherwise as any active effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    bool FUN_140c4ffd0() const;   // the active effect's own test

};

// src: RTTI (ReanimateEffect)
class ReanimateEffect : public ActiveEffect
{
public:
    bool FUN_140c7b5b0() const;

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

bool ReanimateEffect::FUN_140c7b5b0() const
{
    return !unknown0A0 && ActiveEffect::FUN_140c4ffd0();
}
}   // namespace f4m_140c7b5b0

// @f4 0x140c7b960
namespace f4m_140c7b960 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7b960(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7b960

// @f4 0x140c7b9b0
namespace f4m_140c7b9b0 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140c7b9b0(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c7b9b0

// @f4 0x140c7ba00
namespace f4m_140c7ba00 {
struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint8_t pad14[0x1c];
    void* pController;
    uint32_t hTarget;
    uint32_t hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

extern unsigned char DAT_142d31608[];
void FUN_14072e570(void*, void*, float);

void* FUN_140c7ba00(Object* apArg1)
{
    FUN_14072e570(apArg1, 0, 0.0f);
    apArg1->m0 = DAT_142d31608;
    apArg1->pController = 0;
    (&apArg1->hTarget)[0] = 0;
    apArg1->hAimAtTarget = 0;
    apArg1->bFinished = false;
    apArg1->bOwnController = false;
    apArg1->m10 = 0x7f7fffff;
    return apArg1;
}
}   // namespace f4m_140c7ba00

// @f4 0x140c7bb40
namespace f4m_140c7bb40 {
uint64_t FUN_14072e5f0(uint64_t);
class DispatchInterface140c7bb40_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140c7bb40_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d31608[];
extern uint32_t DAT_1438cce04;

uint64_t FUN_140c7bb40(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d31608);
    const uint32_t value2 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value2;
    const uint32_t value4 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return FUN_14072e5f0(arg1);
    }
    reinterpret_cast<DispatchInterface140c7bb40_34*>(value6)->Invoke(arg1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if (value9 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return FUN_14072e5f0(arg1);
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value10 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return FUN_14072e5f0(arg1);
    }
    reinterpret_cast<DispatchInterface140c7bb40_4e*>(value10)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    return FUN_14072e5f0(arg1);
}
}   // namespace f4m_140c7bb40

// @f4 0x140c7be70
namespace f4m_140c7be70 {
extern "C" void* DAT_1458cee98;
extern "C" void FUN_140f0d920(void* a, void* b);

struct Cls_140c7be70 {
    void** vtable;
    uint8_t unk08[8];
    float f10;
    uint8_t unk14[0x2d];
    uint8_t b41;
};

extern "C" void FUN_140c7be70(Cls_140c7be70* self, float value, uint8_t flag)
{
    void** vtbl = self->vtable;
    self->f10 = value;
    self->b41 = 1;
    reinterpret_cast<void(__fastcall*)(Cls_140c7be70*, uint8_t)>(vtbl[0x34])(self, flag);
    vtbl = self->vtable;
    if (reinterpret_cast<bool(__fastcall*)(Cls_140c7be70*)>(vtbl[0x3a])(self)) {
        FUN_140f0d920(DAT_1458cee98, self);
        return;
    }
    vtbl = self->vtable;
    reinterpret_cast<void(__fastcall*)(Cls_140c7be70*, int)>(vtbl[0])(self, 1);
}
}   // namespace f4m_140c7be70

// @f4 0x140c7bed0
namespace f4m_140c7bed0 {
void FUN_140f0d920(char*, char*);
extern char* DAT_1458cee98;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c7bed0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0xBF800000;
    *reinterpret_cast<uint8_t*>((arg0 + 0x41)) = 1;
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[58](arg0);
    if (result2 != 0) {
        char* value3 = DAT_1458cee98;
        FUN_140f0d920(value3, arg0);
        return true;
    }
    return false;
}
}   // namespace f4m_140c7bed0
