// src/f4staging/f4blk_140e10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140e10010
namespace f4m_140e10010 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e10010(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e10010

// @f4 0x140e10090
namespace f4m_140e10090 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e10090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e10090

// @f4 0x140e10120
namespace f4m_140e10120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e10120(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e10120

// @f4 0x140e10140
namespace f4m_140e10140 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e10140(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e10140

// @f4 0x140e10190
namespace f4m_140e10190 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e10190 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e10190 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e10190* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140e10190* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e10190(void* context, Entry140e10190** item)
{
    EntryManager140e10190* manager = DAT_1438ccfd0;
    Entry140e10190* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e10190

// @f4 0x140e101e0
namespace f4m_140e101e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e101e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e101e0

// @f4 0x140e102c0
namespace f4m_140e102c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e102c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e102c0

// @f4 0x140e10300
namespace f4m_140e10300 {
void FUN_1400115b0(void* apArg1);

int FUN_140e10300(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e10300

// @f4 0x140e10330
namespace f4m_140e10330 {
extern "C" int FUN_140e0ff60(void* self, void* other);

struct Cls_140e10330 {
    void* unk00;
};

struct RefCounted_140e10330 {
    void* vtable;
    volatile long refCount;
};

extern "C" int FUN_140e10330(Cls_140e10330* self, void** other)
{
    void* rcx = *other;
    int result = 1;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[3])(rcx);
        if (r == result) {
            void* rdx = *other;
            if (rdx != nullptr) {
                result = FUN_140e0ff60(self->unk00, rdx);
            }
        }
    }
    RefCounted_140e10330* rc = static_cast<RefCounted_140e10330*>(*other);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_140e10330

// @f4 0x140e103c0
namespace f4m_140e103c0 {
struct Form_140e103c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e103c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e103c0** form);

struct Functor_140e103c0
{
    const uint8_t* formType;
    Collector_140e103c0** collector;

    uint32_t operator()(Form_140e103c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e103c0(Functor_140e103c0* self, Form_140e103c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e103c0

// @f4 0x140e104c0
namespace f4m_140e104c0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140e103f0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140e104c0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140e103f0(owner->part, argument);
}
}   // namespace f4m_140e104c0

// @f4 0x140e10530
namespace f4m_140e10530 {
extern "C" {
extern BSSpinLock DAT_1458d0658;
void* __fastcall FUN_1409c5820(const void* mount);
void __fastcall FUN_140e103f0(void* list, const void** fn);
}

// src: PC_PDB_2019 0x140e10530
void __fastcall ForEachPassengerInteraction_140e10530(const void* arMount, const void* arFunctor) {
    void* mgr = FUN_1409c5820(arMount);
    if (mgr) {
        const void* fn = arFunctor;
        BSAutoLock<BSSpinLock> guard(DAT_1458d0658);
        FUN_140e103f0((char*)mgr + 0x18, &fn);
    }
}
}   // namespace f4m_140e10530

// @f4 0x140e105b0
namespace f4m_140e105b0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140e105b0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140e105b0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140e105b0

// @f4 0x140e105f0
namespace f4m_140e105f0 {
extern "C" void* FUN_14124e930(void* param);
extern "C" void FUN_14082e930(void* param, void* param2);

void FUN_140e105f0(void* param)
{
    void* result = FUN_14124e930(param);
    FUN_14082e930(param, result);
}
}   // namespace f4m_140e105f0

// @f4 0x140e10680
namespace f4m_140e10680 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e10680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e10680

// @f4 0x140e106d0
namespace f4m_140e106d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e106d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e106d0

// @f4 0x140e10720
namespace f4m_140e10720 {
struct Object;
struct Owner;
Owner* FUN_140e15fc0(Object* object);
void FUN_140e1aef0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e10720(Object* object)
{
    FUN_140e1aef0(FUN_140e15fc0(object), object);
}
}   // namespace f4m_140e10720

// @f4 0x140e10750
namespace f4m_140e10750 {
struct Object;
struct Owner;
Owner* FUN_140e15fc0(Object* object);
void FUN_140e1b450(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e10750(Object* object)
{
    FUN_140e1b450(FUN_140e15fc0(object), object);
}
}   // namespace f4m_140e10750

// @f4 0x140e10780
namespace f4m_140e10780 {
struct Object;
struct Owner;
Owner* FUN_140e160a0(Object* object);
void FUN_140e1b0a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e10780(Object* object)
{
    FUN_140e1b0a0(FUN_140e160a0(object), object);
}
}   // namespace f4m_140e10780

// @f4 0x140e107b0
namespace f4m_140e107b0 {
struct Object;
struct Owner;
Owner* FUN_140e160a0(Object* object);
void FUN_140e1b5f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140e107b0(Object* object)
{
    FUN_140e1b5f0(FUN_140e160a0(object), object);
}
}   // namespace f4m_140e107b0

// @f4 0x140e107e0
namespace f4m_140e107e0 {
float ReadOptionalFloatAt8Offset44C(const float* const* ptr);

void FUN_1427cd3f0(void* target, uint8_t flag, float value, int zero);
void FUN_14008aad0(void* target, uint8_t flag, float value);

struct Object_140e107e0 {
    virtual void v000();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0A0();
    virtual void v0A8();
    virtual void v0B0();
    virtual void v0B8();
    virtual void v0C0();
    virtual void v0C8();
    virtual void v0D0();
    virtual void v0D8();
    virtual void v0E0();
    virtual void v0E8();
    virtual void v0F0();
    virtual void v0F8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1A0();
    virtual void v1A8();
    virtual void v1B0();
    virtual void v1B8();
    virtual void v1C0();
    virtual void v1C8();
    virtual void v1D0();
    virtual void v1D8();
    virtual void v1E0();
    virtual void v1E8();
    virtual void v1F0();
    virtual void v1F8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2A0();
    virtual void v2A8();
    virtual void v2B0();
    virtual void v2B8();
    virtual void v2C0();
    virtual void v2C8();
    virtual void v2D0();
    virtual void v2D8();
    virtual void v2E0();
    virtual void v2E8();
    virtual void v2F0();
    virtual void v2F8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual void v398();
    virtual void v3A0();
    virtual void v3A8();
    virtual void v3B0();
    virtual void v3B8();
    virtual void v3C0();
    virtual void v3C8();
    virtual void v3D0();
    virtual void v3D8();
    virtual void v3E0();
    virtual void v3E8();
    virtual void v3F0();
    virtual void v3F8();
    virtual void v400();
    virtual void v408();
    virtual void v410();
    virtual void v418();
    virtual void v420();
    virtual void v428();
    virtual void v430();
    virtual void v438();
    virtual void v440();
    virtual void v448();
    virtual void v450();
    virtual void v458();
    virtual void* getTarget460();
    uint8_t pad08[0xf8];
    void* target100;   
    uint8_t pad108[0x1f8];
    const float* const* ptr300;   
};

void FUN_140e107e0(Object_140e107e0* self, uint8_t flag, float value)
{
    float chosen = value;
    if (flag && !(value > 0.0f) && self->ptr300 != 0)
        chosen = ReadOptionalFloatAt8Offset44C(self->ptr300);

    uint8_t useFlag = flag;
    if (flag && !(chosen > 0.0f))
        useFlag = 0;

    void* target = self->getTarget460();
    FUN_1427cd3f0(target, useFlag, chosen, 0);
    FUN_14008aad0(self->target100, useFlag, value);
}
}   // namespace f4m_140e107e0

// @f4 0x140e10890
namespace f4m_140e10890 {
// src: PC_PDB_2019 0x140e10890

class TESForm {
public:
    void** m_vtable;
};

class TESObjectREFR : public TESForm {
public:
};

class MagicItem : public TESForm {
public:
    unsigned int data[8];
};

class SpellItem : public MagicItem {
public:
    unsigned int data2[12];
};

class ForEachSpellVisitor {
public:
    void** m_vtable;
};

class MagicTarget {
public:
    char pad00[0x110];
};

class CombatController {
public:
    char data[8];
};

// The functor that applies a permanent magic effect to a magic caster.
class CastPermanentMagicFunctor {
public:
    void* pCaster;                  // 0x00
    void* pActor;                   // 0x08
    void* pfnNewVoicePower;         // 0x10
    unsigned char eSourceFormType;  // 0x18
    unsigned char eTargetFormType;  // 0x19
    unsigned char bFlags : 3;       // 0x1a
};

template <uint32_t NBytes>
class BSTSmallArrayHeapAllocator {
public:
    void* Data() const {
        return (capacity & 0x80000000u) ? (void*)u.inlineBuffer : u.heapBuffer;
    }

    unsigned int capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    } u;
    BSTArrayBase array;   // the element count lives past the storage
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    bool AddSpell(SpellItem* apSpellIn);

    char pad128[0x210];
    CombatController* pCombatController;
    char pad330[0x80];
    BSTSmallArrayHeapAllocator<8> AddedSpellsA;
};

union Scratch {
    void* array[2];
    CastPermanentMagicFunctor functor;
    struct { void* vtable; SpellItem* spell; bool found; } visitor;
    char event[0x20];
    void* evt[2];
};

extern "C" bool FUN_1400779a0(MagicItem* a);
extern "C" bool FUN_140c6b9b0(MagicTarget* a, MagicItem* b);
extern "C" void FUN_14089ef90(CombatController* a, bool b);
extern "C" void* FUN_14038ad70();
extern "C" void FUN_1407ed840(void* a, unsigned int b, const void* c);
extern "C" void FUN_1407e7740(void* a, TESObjectREFR* b, TESForm* c);
extern "C" void FUN_140e14500(Actor* a, ForEachSpellVisitor* b);
extern "C" int FUN_140c68c20(CastPermanentMagicFunctor* a, MagicItem* b);
extern "C" void* FUN_140e160a0();
struct SpellsLearnedEvent {};
extern "C" void FUN_140e1aab0(void* a, const SpellsLearnedEvent& b);
extern "C" unsigned int FUN_141b10d80(void*, void*, unsigned int, unsigned int);

extern "C" unsigned int DAT_14374ab98;
extern "C" void* DAT_1459d6fd0;
extern "C" char DAT_142d41878;
extern "C" char DAT_140e167b0;
extern "C" char DAT_142c4b9d0;


bool Actor::AddSpell(SpellItem* apSpellIn)
{
    if (!apSpellIn)
        goto fail;

    {
        Scratch scratch;
        if (FUN_1400779a0(apSpellIn)) {
            if (!FUN_140c6b9b0((MagicTarget*)((char*)this + 0x110), apSpellIn)) {
                void* (__thiscall **vt)(Actor*, int) = (void* (__thiscall **)(Actor*, int))this->m_vtable;
                void* caster = vt[0x3e0 / 8](this, 3);
                if (caster) {
                    scratch.functor.bFlags = 0;
                    scratch.functor.pCaster = caster;
                    scratch.functor.pfnNewVoicePower = (void*)&DAT_140e167b0;
                    scratch.functor.pActor = this;
                    scratch.functor.eSourceFormType = 0xff;
                    scratch.functor.eTargetFormType = 0x0a;
                    FUN_140c68c20(&scratch.functor, apSpellIn);
                }
            }
        }

        scratch.visitor.vtable = (void*)&DAT_142d41878;
        scratch.visitor.spell = apSpellIn;
        scratch.visitor.found = false;
        FUN_140e14500(this, (ForEachSpellVisitor*)&scratch.visitor);
        if (scratch.visitor.found)
            goto fail;

        BSTSmallArrayHeapAllocator<8>* alloc = &AddedSpellsA;
        scratch.array[0] = (void*)&DAT_142c4b9d0;
        scratch.array[1] = (void*)alloc;
        unsigned int index = FUN_141b10d80(
            &alloc->array,
            &*(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >*)scratch.array,
            alloc->capacity & 0x7fffffffu, 8);
        if (index != (unsigned int)-1) {
            SpellItem** item = (SpellItem**)alloc->Data() + index;
            if (item)
                *item = apSpellIn;
        }

        if (pCombatController)
            FUN_14089ef90(pCombatController, true);

        unsigned int formType = ((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn);
        if (formType == 0xb) {
            FUN_1407e7740(scratch.event, (TESObjectREFR*)this, (TESForm*)apSpellIn);
            FUN_1407ed840(FUN_14038ad70(), DAT_14374ab98, scratch.event);
            return true;
        }

        if (this == DAT_1459d6fd0) {
            if (((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn) == 0)
                goto notify;
        }
        if (((unsigned int (__thiscall *)(MagicItem*))apSpellIn->m_vtable[0x338 / 8])(apSpellIn) != 9)
            return true;

    notify:
        {
            SpellsLearnedEvent ev;
            FUN_140e1aab0(FUN_140e160a0(), ev);
        }
        return true;
    }
fail:
    return false;
}
}   // namespace f4m_140e10890

// @f4 0x140e10a60
namespace f4m_140e10a60 {
class ActiveEffect;
class Actor;
class TESForm;
class SpellItem;

namespace MagicSystem {
enum SpellType { kDisease = 1, kPower = 2 };
}

class TESForm {};

class MagicItem : public TESForm {
public:
    bool IsPermanent() const;
    MagicSystem::SpellType GetSpellType() const { return vtable->getSpellType(this); }

private:
    struct VTable {
        void* beforeGetSpellType[0x338 / sizeof(void*)];
        MagicSystem::SpellType (*getSpellType)(const MagicItem*);
    };
    const VTable* vtable;
};

class SpellItem : public MagicItem {};

extern "C" const uint32_t DAT_1438cce04;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class MagicTarget {
public:
    bool Dispel(const MagicItem*, BSPointerHandle<Actor>, ActiveEffect*);

private:
    void* vtable;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSCureEvent {
public:
    explicit BGSCureEvent(TESForm* disease);

private:
    TESForm* curedDisease;
};

extern "C" const uint32_t DAT_14374ab94; // BGSCureEvent's event ID.

class BGSStoryEventManager {
public:
    void AddEvent(const BGSCureEvent& event) { AddEvent(DAT_14374ab94, &event); }

protected:
    unsigned AddEvent(unsigned eventID, const void* event);
};

class CombatController {
public:
    void SetInventoryDirty(bool);
};

void EraseInlineRangeByMovingTailOfItemSize8_140e1b310(unsigned char*, unsigned, unsigned);

template <class T> class BSTSmallArrayHeapAllocator {
protected:
    enum { kInline = 0x80000000u };
    uint32_t capacityAndFlags;
    union {
        T* heap;
        T inlineItems[1];
    } storage;
};

template <class T> class BSTSmallArray : public BSTSmallArrayHeapAllocator<T>, public BSTArrayBase {
public:
    unsigned Find(const T& item) const
    {
        unsigned index = UINT32_MAX;
        for (unsigned i = 0; i < this->size && index == UINT32_MAX; ++i) {
            const T* data = this->capacityAndFlags & this->kInline ? this->storage.inlineItems : this->storage.heap;
            if (data[i] == item)
                index = i;
        }
        return index;
    }

    void Erase(unsigned index) { EraseInlineRangeByMovingTailOfItemSize8_140e1b310(reinterpret_cast<unsigned char*>(this), index, 1); }
};

class Actor {
public:
    bool RemoveSpell(SpellItem* spell);
    void RemoveCastPower(SpellItem*);
    void DeselectSpell(MagicItem*);

private:
    char beforeMagicTarget[0x110];
    MagicTarget magicTarget;
    char beforeCombatController[0x328 - 0x118];
    CombatController* combatController;
    char beforeAddedSpells[0x3b0 - 0x330];
    BSTSmallArray<SpellItem*> addedSpells;
};

// src: PC_PDB_2019 0x140e10a60
bool Actor::RemoveSpell(SpellItem* spell)
{
    bool dispelled = false;
    if (spell) {
        if (spell->IsPermanent()) {
            dispelled = magicTarget.Dispel(spell, BSPointerHandle<Actor>(), 0);
            if (spell->GetSpellType() == MagicSystem::kDisease) {
                BGSCureEvent event(spell);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(event);
            }
        }
        const unsigned index = addedSpells.Find(spell);
        if (index < addedSpells.size) {
            if (combatController)
                combatController->SetInventoryDirty(true);
            if (spell->GetSpellType() == MagicSystem::kPower)
                RemoveCastPower(spell);
            DeselectSpell(spell);
            addedSpells.Erase(index);
            dispelled = true;
        }
    }
    return dispelled;
}
}   // namespace f4m_140e10a60

// @f4 0x140e10d40
namespace f4m_140e10d40 {
// FUN_140e10d40: Actor, virtual function slot 252. The address placeholder is used
// because the game's own name for this slot is not known.

// A returned object with a float at offset 0x118.
struct Float118 {
    char unk00[0x118];
    float value;
};

// The relevant part of the Actor vtable: the two slots reached by this function.
struct ActorVTable {
    char unk00[0x458];
    Float118* (*slot458)(void* self, bool which);
    Float118* (*slot460)(void* self);
};

// The Actor layout fields used here.
struct ActorSelf {
    ActorVTable* vtable;
    char unk08[0x2f8];
    void* unk300;
};

extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_140e488b0(void* target, float value);
extern "C" void* DAT_1459d6fd0;

void FUN_140e10d40(ActorSelf* self, float value) {
    if (FUN_140db8920(self))
        return;

    FUN_140e488b0(self->unk300, value);

    if (self == DAT_1459d6fd0) {
        Float118* result = self->vtable->slot458(self, false);
        if (result)
            result->value = value;
        result = self->vtable->slot458(self, true);
        if (result)
            result->value = value;
    } else {
        Float118* result = self->vtable->slot460(self);
        if (result)
            result->value = value;
    }
}
}   // namespace f4m_140e10d40

// @f4 0x140e10dd0
namespace f4m_140e10dd0 {
extern float DAT_142c48d60;

int FUN_140db8920(void* self);
float FUN_140e488d0(void* object);

struct ObjectWithTarget_140e10dd0 {
    char unk000[0x300];
    void* target;
};

float FUN_140e10dd0(ObjectWithTarget_140e10dd0* self)
{
    if (FUN_140db8920(self) == 0) {
        return FUN_140e488d0(self->target);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140e10dd0

// @f4 0x140e10e10
namespace f4m_140e10e10 {
extern "C" float FUN_140e77fa0(void* rcx);

extern "C" {
    extern float DAT_142c48d60;
}

struct Obj_140e10e10 {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" float FUN_140e10e10(Obj_140e10e10* self)
{
    void* ptr = self->unk300;
    if (ptr != nullptr)
    {
        return FUN_140e77fa0(ptr);
    }

    return DAT_142c48d60;
}
}   // namespace f4m_140e10e10

// @f4 0x140e10e30
namespace f4m_140e10e30 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e77fd0(Part* part);

// Passes the part on when there is one.
void FUN_140e10e30(Owner* owner)
{
    if (owner->part)
        FUN_140e77fd0(owner->part);
}
}   // namespace f4m_140e10e30

// @f4 0x140e10ea0
namespace f4m_140e10ea0 {
struct Object;
struct Localm18;
struct Result0;
class Type3_8;

struct Object
{
	char pad00[0xf8];
	unsigned __int64 uf8;
};

struct Localm18
{
	char pad00[0x8];
	Type3_8* p8;
};

struct Result0
{
	unsigned __int64 u0;
};

class Type3_8
{

public:
	virtual unsigned __int64 V0(unsigned int);
	volatile long u8;
};

Result0* FUN_140dffd00(Object*, void*);
unsigned __int64 FUN_1401ac760(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_140e10ea0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	if (apThis->uf8)
	{
	Result0* r0 = FUN_140dffd00(apThis, &kLocalm18);
	unsigned __int64 r1 = FUN_1401ac760(apThis->uf8, r0->u0, auiArg1);
	Type3_8* v0 = kLocalm18.p8;
	unsigned __int64 v2;
	v2 = r1;
	if (v0)
	{
	unsigned __int64 v1;
	v1 = r1;
	if (!_InterlockedDecrement(&v0->u8))
	{
	unsigned __int64 r2 = v0->V0(1);
	v1 = r2;
	}
	v2 = v1;
	}
	}
}
}   // namespace f4m_140e10ea0
