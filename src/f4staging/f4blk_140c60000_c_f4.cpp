// src/f4staging/f4blk_140c60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140c6c7d0
namespace f4m_140c6c7d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.
extern const void* DAT_142c49db8[];

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

extern void FUN_141b10d00(BSTArrayBase* self) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern bool FUN_141b10d50(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator* self) throw();

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) throw() : current(p) {}
    T& operator*() const throw() { return *current; }
    BSTArrayIterator& operator++() throw() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const throw() { return current != other.current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const throw() {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const throw() {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return Iterator(last);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() {
        this->allocator = 0;
        this->data = 0;
        this->capacity = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray() throw() {
        if (this->data) {
            FUN_141b114b0(this);
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
    void Reserve(uint32_t count) throw() {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, sizeof(T));
    }
};

class ActiveEffect;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class TESObjectREFR {
public:
    RefHandle GetHandle() throw();
};

class TaskQueueInterface {
public:
    void QueueRemoveActiveEffect(RefHandle ahTarget, ActiveEffect& arEffect) throw();
};
extern TaskQueueInterface* DAT_145ac64f0;

struct ActiveEffectList {
    BSTArray<ActiveEffect*, BSTArrayHeapAllocator> array;
    unsigned char visitors;
};

class MagicTarget;
struct UpdateTargetFunctor {
    float* pfSecondsElapsed;
    BSScrapArray<ActiveEffect*>* pRemoveEffects;
};
extern int FUN_140c6e5e0(UpdateTargetFunctor* self, ActiveEffect** arpEffect) throw();

class MagicTarget {
public:
    struct SpellDispelData;
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool IsActor();
    virtual void Unk4();
    virtual void Unk5();
    virtual bool CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    bool IsActorNoThrow() throw() { return IsActor(); }
    TESObjectREFR* GetTargetStatsObjectNoThrow() throw() { return GetTargetStatsObject(); }
    ActiveEffectList* GetActiveEffectListNoThrow() throw() { return GetActiveEffectList(); }
    void UpdateTarget(float afSecondsElapsed);
private:
    void DispelQueuedSpells() throw();
};

// src: PC_PDB_2019 0x140c6c7d0
void MagicTarget::UpdateTarget(float afSecondsElapsed) {
    if (IsActorNoThrow()) {
        Actor* actor = (Actor*)((char*)this - 0x110);
        if (!actor || !actor->pCurrentProcess)
            return;
    }
    ucFlags |= 1;
    BSScrapArray<ActiveEffect*> removeeffectA;
    removeeffectA.Reserve(32);
    {
        UpdateTargetFunctor functor = {&afSecondsElapsed, &removeeffectA};
        ActiveEffectList* list = GetActiveEffectListNoThrow();
        if (list) {
            ++list->visitors;
            for (BSTArrayIterator<ActiveEffect*> it = list->array.begin(), end = list->array.end(); it != end; ++it)
                if (FUN_140c6e5e0(&functor, &*it) != 1)
                    break;
            --list->visitors;
        }
    }
    for (BSTArrayIterator<ActiveEffect*> it = removeeffectA.begin(), end = removeeffectA.end(); it != end; ++it) {
        ActiveEffect* effect = *it;
        TESObjectREFR* ref = IsActorNoThrow() ? (TESObjectREFR*)((char*)this - 0x110) : 0;
        if (!ref)
            ref = GetTargetStatsObjectNoThrow();
        if (ref) {
            TaskQueueInterface* queue = DAT_145ac64f0;
            queue->QueueRemoveActiveEffect(ref->GetHandle(), *effect);
        }
    }
    ucFlags &= ~1;
    DispelQueuedSpells();
}
}   // namespace f4m_140c6c7d0

// @f4 0x140c6c9c0
namespace f4m_140c6c9c0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c6c9c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MagicTarget;
class MagicItem;
class NiNode;

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct Unknown140c6c9c0Controller {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class ActiveEffect {
    friend class MagicTarget;

public:
    virtual ~ActiveEffect();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsInactive() const { return ((uiFlags >> 16) & 1) != 0; }

    uint32_t uiRefCount;
    Unknown140c6c9c0Controller HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;

protected:
    void UpdateEffect(float afElapsedTimeDelta);
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.
class Unknown140c6c9c0EffectPtr {
public:
    Unknown140c6c9c0EffectPtr(const Unknown140c6c9c0EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown140c6c9c0Iterator {
public:
    explicit Unknown140c6c9c0Iterator(Unknown140c6c9c0EffectPtr* item) : item(item) {}
    Unknown140c6c9c0EffectPtr*& Get() { return item; }
    Unknown140c6c9c0EffectPtr& operator*() const { return *item; }
    Unknown140c6c9c0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c6c9c0Iterator& other) const { return item != other.item; }

    Unknown140c6c9c0EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown140c6c9c0Result {
    kStop = 0,
    kContinue = 1
};

class Unknown140c6c9c0DoneEffectGatherFunctor;

// BSTArrayHeapAllocator and BSTArrayBase constructors.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

class Unknown140c6c9c0Array;

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> destructor.
// src: f4decomp_symbols.json
void FUN_140c72320(Unknown140c6c9c0Array* array) throw();

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
class Unknown140c6c9c0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c6c9c0Array()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~Unknown140c6c9c0Array() { FUN_140c72320(this); }

    Unknown140c6c9c0EffectPtr* Data() const { return static_cast<Unknown140c6c9c0EffectPtr*>(data); }

    Unknown140c6c9c0Iterator begin()
    {
        Unknown140c6c9c0EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140c6c9c0EffectPtr*>(data);
        }
        return Unknown140c6c9c0Iterator(first);
    }
    Unknown140c6c9c0Iterator end()
    {
        Unknown140c6c9c0EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140c6c9c0EffectPtr*>(data) + size;
        }
        return Unknown140c6c9c0Iterator(last);
    }

    // BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>.  src: PC_PDB_2019 0x140c70eb0
    Unknown140c6c9c0Result FUN_140c70eb0(Unknown140c6c9c0DoneEffectGatherFunctor& functor);
};

// Gathers effects.  src: PC_PDB_2019 (StartSpellHelpers::EffectGatherFunctor, 24 bytes)
class Unknown140c6c9c0EffectGatherFunctor {
public:
    Unknown140c6c9c0Array Effects;
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor)
class Unknown140c6c9c0DoneEffectGatherFunctor : public Unknown140c6c9c0EffectGatherFunctor {
};

// Gathers the active effects of one spell.  src: PC_PDB_2019 (StartSpellHelpers::SpellEffectGatherFunctor)
class Unknown140c6c9c0SpellEffectGatherFunctor : public Unknown140c6c9c0EffectGatherFunctor {
public:
    explicit Unknown140c6c9c0SpellEffectGatherFunctor(MagicItem* apSpell) { pSpell = apSpell; }

    MagicItem* pSpell;
};

// The active effects on a target.  src: PC_PDB_2019 ActiveEffectList
class ActiveEffectList {
public:
    void Remove(ActiveEffect& arEffect);

    Unknown140c6c9c0Array DataA;
    uint8_t ucIterating;
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL {
public:
    NiNode* Get3D() const;
};

// src: PC_PDB_2019 TESObjectREFR (formType at 0x1a, parentCell at 0xb8; Actor currentProcess at 0x300)
class Unknown140c6c9c0Ref {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiNode* Unk460() const;

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* parentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* currentProcess;
};

// src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Unk08();
    virtual Unknown140c6c9c0Ref* Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual ActiveEffectList* Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50(ActiveEffect* apEffect);

    void StartSpell(MagicItem* apSpell);

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

// The player.
extern Unknown140c6c9c0Ref* DAT_1459d6fd0;

struct Unknown140c6c9c0Settings;
extern Unknown140c6c9c0Settings* DAT_1458d0898;

// The value the player check reads at 0x1e0 of the object above.
struct Unknown140c6c9c0Settings {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint32_t unk1e0;
};

// Updates the effects the spell already has on the target once its 3D is loaded; on the player, also removes the
// effects that are done.
// src: PC_PDB_2019 0x140c6c9c0
void MagicTarget::StartSpell(MagicItem* apSpell)
{
    Unknown140c6c9c0Ref* pTarget = Unk10();
    if (pTarget) {
        Unknown140c6c9c0Ref* pActor = pTarget->formType == 0x41 ? pTarget : nullptr;
        if ((!pActor || pActor->currentProcess) && pTarget->Unk460() && pTarget->parentCell && pTarget->parentCell->Get3D()) {
            Unknown140c6c9c0SpellEffectGatherFunctor gatherSpellEffects(apSpell);
            ActiveEffectList* pList = Unk38();
            if (pList) {
                ++pList->ucIterating;
                for (auto& effect : pList->DataA) {
                    if (effect.pObject && effect->pSpell == gatherSpellEffects.pSpell && !effect->IsInactive()) {
                        Unknown140c6c9c0Functor functor;
                        functor.vtable = DAT_142c4a948;
                        functor.allocator = &gatherSpellEffects.Effects;
                        uint32_t index = gatherSpellEffects.Effects.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), gatherSpellEffects.Effects.capacity, sizeof(Unknown140c6c9c0EffectPtr));
                        functor.vtable = DAT_142c496c8;
                        if (index != (uint32_t)-1) {
                            new (gatherSpellEffects.Effects.Data() + index) Unknown140c6c9c0EffectPtr(effect);
                        }
                    }
                }
                --pList->ucIterating;
            }
            for (uint32_t i = 0; i < gatherSpellEffects.Effects.size; ++i) {
                gatherSpellEffects.Effects.Data()[i]->UpdateEffect(0.0f);
            }
            if (pTarget == DAT_1459d6fd0 && DAT_1458d0898->unk1e0 > 0) {
                Unknown140c6c9c0DoneEffectGatherFunctor gatherDoneEffects;
                ActiveEffectList* pDoneList = Unk38();
                if (pDoneList) {
                    ++pDoneList->ucIterating;
                    pDoneList->DataA.FUN_140c70eb0(gatherDoneEffects);
                    --pDoneList->ucIterating;
                }
                for (uint32_t i = 0; i < gatherDoneEffects.Effects.size; ++i) {
                    ActiveEffect* pEffect = gatherDoneEffects.Effects.Data()[i].pObject;
                    if (pEffect) {
                        ActiveEffectList* pEffectList = Unk38();
                        if (pEffectList) {
                            Unk50(pEffect);
                            pEffect->Unk18();
                            pEffectList->Remove(*pEffect);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140c6c9c0
