// src/f4staging/f4blk_140e10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <new>

// @f4 0x140e16060
namespace f4m_140e16060 {
char* FUN_140e15fc0();
void FUN_140e1a7b0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140e16060(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (arg0 != 0) {
        if (arg1 != 0) {
            out1.f0 = arg0;
            out1.f8 = arg1;
            char* result1 = FUN_140e15fc0();
            FUN_140e1a7b0(result1, &out1);
        }
    }
}
}   // namespace f4m_140e16060

// @f4 0x140e160a0
namespace f4m_140e160a0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ac7288;
extern EventSource DAT_145ac7230;
void FUN_142bdef20();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140e160a0()
{
	if (!(DAT_145ac7288 & 1))
	{
		DAT_145ac7288 |= 1;
		DAT_145ac7230.kLock.owningThread = 0;
		DAT_145ac7230.kLock.lockCount = 0;
		(void)DAT_145ac7230.kLock;
		InitArray(&DAT_145ac7230.kSinks);
		InitArray(&DAT_145ac7230.kPendingRegister);
		InitArray(&DAT_145ac7230.kPendingUnregister);
		DAT_145ac7230.ucNotifying = 0;
		FUN_142936bcc(FUN_142bdef20);
	}
	return &DAT_145ac7230;
}
}   // namespace f4m_140e160a0

// @f4 0x140e16140
namespace f4m_140e16140 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140e160a0();
void FUN_140e1aab0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140e16140()
{
    Scratch scratch;
    FUN_140e1aab0(FUN_140e160a0(), &scratch);
}
}   // namespace f4m_140e16140

// @f4 0x140e16190
namespace f4m_140e16190 {
typedef uint64_t (*MemberCallback140e16190_1b)(uint64_t);
typedef uint64_t (*MemberCallback140e16190_2b)(uint64_t);
uint64_t FUN_140e12560(uint64_t, uint64_t);

uint64_t FUN_140e16190(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult271 = (*reinterpret_cast<const MemberCallback140e16190_1b*>(value211 + 0x348))(arg2);
        if (!(static_cast<uint32_t>(callResult271) != 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult431 = (*reinterpret_cast<const MemberCallback140e16190_2b*>(value371 + 0x358))(arg2);
            if (!(static_cast<uint32_t>(callResult431) != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t callResult601 = FUN_140e12560(value531, arg2);
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value651) = static_cast<uint8_t>(callResult601);
            }
        }
    }
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value801 = *reinterpret_cast<const uint8_t*>(value701);
    return static_cast<uint8_t>(value801 != static_cast<uint8_t>(0));
}
}   // namespace f4m_140e16190

// @f4 0x140e16200
namespace f4m_140e16200 {
class ExtraDataList;
class TESForm;
struct ObjectInstance
{
    TESForm* object;            // 0x00
    void* instanceData;         // 0x08
};
struct InventoryStack
{
    uint64_t unk00, unk08, unk10;
    ExtraDataList* extraData;   // 0x18
};

class EnchantmentItem;
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* form, const ExtraDataList* extraData);
};

// Used by Actor::GetCurrentWeaponEnchantment for the equipped stack of the weapon.
EnchantmentItem* FUN_140e16200(const ObjectInstance& weapon, const InventoryStack& stack)
{
    return TESEnchantableForm::GetFormEnchanting(weapon.object, stack.extraData);
}
}   // namespace f4m_140e16200

// @f4 0x140e16220
namespace f4m_140e16220 {
class AlchemyItem;
class ExtraDataList;
AlchemyItem* GetAppliedPoison(const ExtraDataList*);
struct Entry_140e16220 { unsigned char unknown[0x18]; ExtraDataList* extra; };

AlchemyItem* FUN_140e16220(void*, const Entry_140e16220* entry)
{
    return GetAppliedPoison(entry->extra);
}
}   // namespace f4m_140e16220

// @f4 0x140e163b0
namespace f4m_140e163b0 {
extern "C" void FUN_140c63450(void* a, void* b, void* c, int d);

struct Cls_140e163b0 {
    void* unk00;
    void* unk08;
};

extern "C" int FUN_140e163b0(Cls_140e163b0* self, void* arg)
{
    if (arg != nullptr) {
        void* p = self->unk00;
        void* vtable = *reinterpret_cast<void**>(p);
        typedef void* (*Fn)(void*, int);
        void* result = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x3e0))(p, 3);
        void* r8 = *reinterpret_cast<void**>(self->unk08);
        FUN_140c63450(result, arg, r8, 0);
    }
    return 1;
}
}   // namespace f4m_140e163b0

// @f4 0x140e16430
namespace f4m_140e16430 {
class ScrapHeap;

// src: reasoned names for the spell casting and delivery checks.
namespace MagicSystem {
enum CastingType { kConstantEffect };
enum Delivery { kSelf };
}

// src: RTTI, with casting and delivery slots inferred from the worn enchantment checks.
class MagicItem {
public:
    // The primary virtual table includes inherited entries.
    virtual void UnmappedVirtual00();
    virtual void UnmappedVirtual01();
    virtual void UnmappedVirtual02();
    virtual void UnmappedVirtual03();
    virtual void UnmappedVirtual04();
    virtual void UnmappedVirtual05();
    virtual void UnmappedVirtual06();
    virtual void UnmappedVirtual07();
    virtual void UnmappedVirtual08();
    virtual void UnmappedVirtual09();
    virtual void UnmappedVirtual0A();
    virtual void UnmappedVirtual0B();
    virtual void UnmappedVirtual0C();
    virtual void UnmappedVirtual0D();
    virtual void UnmappedVirtual0E();
    virtual void UnmappedVirtual0F();
    virtual void UnmappedVirtual10();
    virtual void UnmappedVirtual11();
    virtual void UnmappedVirtual12();
    virtual void UnmappedVirtual13();
    virtual void UnmappedVirtual14();
    virtual void UnmappedVirtual15();
    virtual void UnmappedVirtual16();
    virtual void UnmappedVirtual17();
    virtual void UnmappedVirtual18();
    virtual void UnmappedVirtual19();
    virtual void UnmappedVirtual1A();
    virtual void UnmappedVirtual1B();
    virtual void UnmappedVirtual1C();
    virtual void UnmappedVirtual1D();
    virtual void UnmappedVirtual1E();
    virtual void UnmappedVirtual1F();
    virtual void UnmappedVirtual20();
    virtual void UnmappedVirtual21();
    virtual void UnmappedVirtual22();
    virtual void UnmappedVirtual23();
    virtual void UnmappedVirtual24();
    virtual void UnmappedVirtual25();
    virtual void UnmappedVirtual26();
    virtual void UnmappedVirtual27();
    virtual void UnmappedVirtual28();
    virtual void UnmappedVirtual29();
    virtual void UnmappedVirtual2A();
    virtual void UnmappedVirtual2B();
    virtual void UnmappedVirtual2C();
    virtual void UnmappedVirtual2D();
    virtual void UnmappedVirtual2E();
    virtual void UnmappedVirtual2F();
    virtual void UnmappedVirtual30();
    virtual void UnmappedVirtual31();
    virtual void UnmappedVirtual32();
    virtual void UnmappedVirtual33();
    virtual void UnmappedVirtual34();
    virtual void UnmappedVirtual35();
    virtual void UnmappedVirtual36();
    virtual void UnmappedVirtual37();
    virtual void UnmappedVirtual38();
    virtual void UnmappedVirtual39();
    virtual void UnmappedVirtual3A();
    virtual void UnmappedVirtual3B();
    virtual void UnmappedVirtual3C();
    virtual void UnmappedVirtual3D();
    virtual void UnmappedVirtual3E();
    virtual void UnmappedVirtual3F();
    virtual void UnmappedVirtual40();
    virtual void UnmappedVirtual41();
    virtual void UnmappedVirtual42();
    virtual void UnmappedVirtual43();
    virtual void UnmappedVirtual44();
    virtual void UnmappedVirtual45();
    virtual void UnmappedVirtual46();
    virtual void UnmappedVirtual47();
    virtual void UnmappedVirtual48();
    virtual void UnmappedVirtual49();
    virtual void UnmappedVirtual4A();
    virtual void UnmappedVirtual4B();
    virtual void UnmappedVirtual4C();
    virtual void UnmappedVirtual4D();
    virtual void UnmappedVirtual4E();
    virtual void UnmappedVirtual4F();
    virtual void UnmappedVirtual50();
    virtual void UnmappedVirtual51();
    virtual void UnmappedVirtual52();
    virtual void UnmappedVirtual53();
    virtual void UnmappedVirtual54();
    virtual void UnmappedVirtual55();
    virtual void UnmappedVirtual56();
    virtual void UnmappedVirtual57();
    virtual void UnmappedVirtual58();
    virtual void UnmappedVirtual59();
    virtual void UnmappedVirtual5A();
    virtual void UnmappedVirtual5B();
    virtual void UnmappedVirtual5C();
    virtual void UnmappedVirtual5D();
    virtual void UnmappedVirtual5E();
    virtual void UnmappedVirtual5F();
    virtual void UnmappedVirtual60();
    virtual void UnmappedVirtual61();
    virtual void UnmappedVirtual62();
    virtual void UnmappedVirtual63();
    virtual void UnmappedVirtual64();
    virtual void UnmappedVirtual65();
    virtual void UnmappedVirtual66();
    virtual void UnmappedVirtual67();
    virtual void UnmappedVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery(MagicSystem::Delivery delivery);
    virtual MagicSystem::Delivery GetDelivery() const;
};

// src: RTTI.
class EnchantmentItem : public MagicItem {};

// src: PC_PDB_2019 0x140c6b9b0
class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* spell);
};

// src: PC_PDB_2019 0x140e12560
class Actor : public TESObjectREFR, public MagicTarget {
public:
    bool CanCastWornEnchantment(EnchantmentItem* enchantment);
};

// src: PC_PDB_2019 0x140c63450
class MagicCaster {
public:
    void CastWornEnchantment(MagicItem* spell, TESBoundObject* source, bool worn);
};

// src: RTTI and the array storage layout.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    TESBoundObject** data;
    uint32_t capacity;
};

// src: reasoned name for the list of objects whose enchantments were applied.
struct WornEnchantmentObjects : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized()
    {
        const uint32_t oldCapacity = capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, oldCapacity, sizeof(*data));
    }
};

// src: reasoned name for the shared state used to apply enchantments.
struct WornEnchantmentContext {
    Actor* actor;
    MagicCaster* caster;
    WornEnchantmentObjects appliedObjects;
};

// src: container visitor result from symbol names.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// src: reasoned name for the captures used when applying a worn enchantment.
struct ApplyWornEnchantment {
    WornEnchantmentContext& context;
    TESBoundObject*& object;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnch) const;
};

// src: PC_PDB_2019 0x140e16430
BSContainer::ForEachResult ApplyWornEnchantment::operator()(EnchantmentItem* apEnch) const
{
    if (!apEnch || apEnch->GetCastingType() != MagicSystem::kConstantEffect ||
        apEnch->GetDelivery() != MagicSystem::kSelf || context.actor->IsSpellTarget(apEnch)) {
        return BSContainer::kContinue;
    }

    TESBoundObject* source = object;
    uint32_t found = UINT32_MAX;
    const uint32_t count = context.appliedObjects.size;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i) {
        if (context.appliedObjects.data[i] == source) {
            found = i;
        }
    }

    if (found == UINT32_MAX && context.actor->CanCastWornEnchantment(apEnch)) {
        context.caster->CastWornEnchantment(apEnch, object, true);

        TESBoundObject* addedObject = object;
        WornEnchantmentObjects& objects = context.appliedObjects;
        new (&objects.data[objects.AddUninitialized()]) TESBoundObject*(addedObject);
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_140e16430

// @f4 0x140e16590
namespace f4m_140e16590 {
uint64_t FUN_140e12560(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140c63450(uint64_t, uint64_t, uint64_t, uint8_t);

uint32_t FUN_140e16590(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_140e12560(value1, arg2, arg3, arg4);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
    FUN_140c63450(value6, arg2, value5, 1);
    return 1;
}
}   // namespace f4m_140e16590

// @f4 0x140e165f0
namespace f4m_140e165f0 {
struct Actor { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();  virtual int IsDead(); virtual void v106(); virtual int IsUnconscious(); };
struct Caps {
    bool* found;
    bool FUN_140e165f0(Actor* a);
};
bool Caps::FUN_140e165f0(Actor* a) {
    if (a && !a->IsDead() && !a->IsUnconscious()) *found = true;
    return !*found;
}
}   // namespace f4m_140e165f0

// @f4 0x140e16650
namespace f4m_140e16650 {
extern "C" void FUN_140078140(void* self);

struct VTable_140e16650 {
    uint64_t unk_field_1[105];
    uint32_t (__fastcall* func348)(void* self);
    uint64_t unk_field_2;
    uint32_t (__fastcall* func358)(void* self);
};

struct Object_140e16650 {
    VTable_140e16650* vtable;
};

extern "C" int32_t FUN_140e16650(void* unused, Object_140e16650* obj)
{
    if (obj != nullptr) {
        if (obj->vtable->func348(obj) == 0) {
            if (obj->vtable->func358(obj) == 0) {
                FUN_140078140(obj);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e16650

// @f4 0x140e166a0
namespace f4m_140e166a0 {
extern "C" void FUN_140078140(void* self);

struct Cls_140e166a0 {
    uint8_t unk00[0x348];
    int (__fastcall* vfn348)(Cls_140e166a0*);
    uint8_t unk350[0x08];
    int (__fastcall* vfn358)(Cls_140e166a0*);
};

extern "C" int FUN_140e166a0(Cls_140e166a0* self)
{
    if (self != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self);
        if (((int (__fastcall*)(Cls_140e166a0*))vtbl[0x348 / 8])(self) == 0) {
            vtbl = *reinterpret_cast<void***>(self);
            if (((int (__fastcall*)(Cls_140e166a0*))vtbl[0x358 / 8])(self) == 0) {
                FUN_140078140(self);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e166a0

// @f4 0x140e16700
namespace f4m_140e16700 {
extern "C" void FUN_140078340(void* self, uint8_t flag);

struct VTable_140e16700 {
    uint64_t unk_field_1[105];
    int32_t (__fastcall* func348)(void* self);
    uint64_t unk_field_2;
    int32_t (__fastcall* func358)(void* self);
};

struct Object_140e16700 {
    VTable_140e16700* vtable;
};

extern "C" int32_t FUN_140e16700(void* self, Object_140e16700* obj)
{
    if (obj != nullptr) {
        if (obj->vtable->func348(obj) == 0) {
            if (obj->vtable->func358(obj) == 0) {
                FUN_140078340(obj, 1);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e16700

// @f4 0x140e16750
namespace f4m_140e16750 {
// Drops one reference from the object once it is no longer used.  src: reasoned name
void FUN_140078340(void* self, bool release);

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x348 / 8];
    int (*isBusy)(Object*);      // +0x348
    void* pad350;
    int (*isLocked)(Object*);    // +0x358
};

struct Object {
    ObjectVTable* vtable;  // +0x00
};

int FUN_140e16750(Object* self)
{
    if (self && self->vtable->isBusy(self) == 0 && self->vtable->isLocked(self) == 0)
        FUN_140078340(self, true);

    return 1;
}
}   // namespace f4m_140e16750

// @f4 0x140e167b0
namespace f4m_140e167b0 {
extern "C" void FUN_1407e76d0(void* out, void* a, void* b);
extern "C" void* FUN_14038ad70();
extern "C" void FUN_1407ed840(void* self, uint32_t id, void* ptr);
extern "C" uint32_t DAT_14374ab90;

struct Cls_140e167b0 {
    void** vtable;
};

extern "C" void FUN_140e167b0(Cls_140e167b0* self, void* arg)
{
    void** vt = self->vtable;
    typedef int (*Fn)(Cls_140e167b0*);
    int result = reinterpret_cast<Fn>(vt[0x338 / 8])(self);
    if (result == 1) {
        uint8_t buf[0x10];
        FUN_1407e76d0(buf, arg, self);
        void* mgr = FUN_14038ad70();
        FUN_1407ed840(mgr, DAT_14374ab90, buf);
    }
}
}   // namespace f4m_140e167b0

// @f4 0x140e16810
namespace f4m_140e16810 {
struct Object;

struct Object
{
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
    virtual int vf103();
    virtual void vf104();
    virtual int vf105();
};

extern void* DAT_1459d6fd0;
unsigned char FUN_1400779a0(void*);
unsigned char FUN_140d73f50(void*, void*);

bool FUN_140e16810(void* apArg1, Object* apArg2)
{
    unsigned char result = FUN_140d73f50(apArg1, apArg2);
    if (result != 0)
    {
        int result2 = apArg2->vf103();
        if (result2 == 6)
        {
            int result3 = apArg2->vf105();
            if (result3 == 0)
            {
                return false;
            }
        }
        uint32_t value7;
        if ((void*)apArg1 == (void*)DAT_1459d6fd0)
        {
            unsigned char result4 = FUN_1400779a0(apArg2);
            value7 = (result4 == 0);
        }
        else
        {
            int result5 = apArg2->vf103();
            value7 = (result5 != 4);
        }
        if (value7 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e16810

// @f4 0x140e168a0
namespace f4m_140e168a0 {
inline uint32_t QuerySelectionMode(void *object) {
  typedef uint32_t (*Query)(void *);
  return reinterpret_cast<Query>((*static_cast<void ***>(object))[107])(object);
}

// src: reasoned predicate selecting the unconditional or virtual mode cases.
bool MatchesRequestedSelectionMode(void *object, uint32_t mode) {
  if (mode == 0x15 ||
      (mode == 0x16 && QuerySelectionMode(object) == 2) ||
      (mode == 0x18 && QuerySelectionMode(object) == 0) ||
      (mode == 0x17 && QuerySelectionMode(object) == 1))
    return true;
  return false;
}
}   // namespace f4m_140e168a0

// @f4 0x140e16900
namespace f4m_140e16900 {
// src: RTTI
class Actor;
// src: RTTI
class MagicItemTraversalFunctor;

// src: PC_PDB_2019 0x1400793b0
class MagicItem {
public:
    void Traverse(MagicItemTraversalFunctor& functor) const;  // src: PC_PDB_2019 0x1400793b0
};

// Virtual table of the stop/start equip ability functor.
extern void* DAT_142d418a8;

struct EquipAbilityFunctor_140e16900 {
    EquipAbilityFunctor_140e16900(Actor* actor, bool start)
    {
        unk08 = 0;
        unk0C = 0;
        vftable = &DAT_142d418a8;
        target = actor;
        starting = start;
    }

    void* vftable;
    uint32_t unk08;
    uint32_t unk0C;
    Actor* target;
    bool starting;
};

// src: PC_PDB_2019 0x140e16900
void FUN_140e16900(Actor& arTarget, MagicItem& arSpell, bool abStart)
{
    EquipAbilityFunctor_140e16900 functor(&arTarget, abStart);
    arSpell.Traverse(reinterpret_cast<MagicItemTraversalFunctor&>(functor));
}
}   // namespace f4m_140e16900

// @f4 0x140e16940
namespace f4m_140e16940 {
struct SlotObject;
struct SlotManager;
struct SlotOwner;

void FUN_140c63910(SlotObject* object, bool enable) throw();
void FUN_140d5c6e0(SlotManager* manager, SlotOwner* owner, int32_t slot, bool keep, bool notify) throw();

extern SlotManager* DAT_145ac64f0;

struct SlotOwner {
    bool FUN_140e16940(int32_t slot, bool keep) throw();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    SlotObject* objects[4];
    void* entries[5];
};

// Tells the manager about a slot that is in use and, unless it is kept or is slot 4, switches the slot's object on.
bool SlotOwner::FUN_140e16940(int32_t slot, bool keep) throw()
{
    if (entries[slot]) {
        FUN_140d5c6e0(DAT_145ac64f0, this, slot, keep, true);
        if (!keep && slot != 4) {
            SlotObject* object = objects[slot];
            if (object) {
                FUN_140c63910(object, true);
            }
        }
        return keep;
    }
    return false;
}
}   // namespace f4m_140e16940

// @f4 0x140e169e0
namespace f4m_140e169e0 {
struct Object;
struct Arg1;
class Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239(Arg1*, unsigned int);
};



unsigned int FUN_140e169e0(Object* apThis, Arg1* apArg1)
{
	apThis->p0->V239(apArg1, apArg1->u18);
	return 1;
}
}   // namespace f4m_140e169e0

// @f4 0x140e16a20
namespace f4m_140e16a20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e16a20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e16a20

// @f4 0x140e16aa0
namespace f4m_140e16aa0 {
extern void* DAT_1438ccfd0;
extern void FUN_140006a20(void*, void*, uint32_t);

bool FUN_140e16aa0(uint32_t* p1, void** p2)
{
    void* v = *p2;
    if (v != 0) {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, v, *p1);
    }
    return false;
}
}   // namespace f4m_140e16aa0

// @f4 0x140e16b20
namespace f4m_140e16b20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e16b20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e16b20

// @f4 0x140e16bb0
namespace f4m_140e16bb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e16bb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e16bb0

// @f4 0x140e16bd0
namespace f4m_140e16bd0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e16bd0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e16bd0

// @f4 0x140e16c20
namespace f4m_140e16c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e16c20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e16c20

// @f4 0x140e16c70
namespace f4m_140e16c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e16c70(ManagedObject* const& object)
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
}   // namespace f4m_140e16c70

// @f4 0x140e16cf0
namespace f4m_140e16cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e16cf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e16cf0

// @f4 0x140e16d40
namespace f4m_140e16d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e16d40(ManagedObject* const& object)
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
}   // namespace f4m_140e16d40

// @f4 0x140e16dc0
namespace f4m_140e16dc0 {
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
int FUN_140e16dc0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e16dc0

// @f4 0x140e16e00
namespace f4m_140e16e00 {
void FUN_1400115b0(void* apArg1);

int FUN_140e16e00(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e16e00

// @f4 0x140e16e80
namespace f4m_140e16e80 {
uint64_t FUN_1401a6c20(uint64_t, uint32_t);
uint64_t FUN_140e18ea0(uint64_t, uint64_t);

uint32_t FUN_140e16e80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1401a6c20(arg2, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value4 != value3)) {
            FUN_140e18ea0(arg2, value2);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
            return static_cast<uint32_t>(value6 == static_cast<uint64_t>(0));
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
        return static_cast<uint32_t>(value5 == static_cast<uint64_t>(0));
    }
    return 1;
}
}   // namespace f4m_140e16e80

// @f4 0x140e16f70
namespace f4m_140e16f70 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
struct FindEquippedExtraFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    BSContainer::ForEachResult FUN_140e18e30(FindEquippedExtraFunctor& arFunctor);   // BGSInventoryItem::ForEachStack<FindEquippedExtraFunctor>

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Finds the stack of an equipped object (the object first).  src: PC_PDB_2019 (FindEquippedExtraFunctor)
struct FindEquippedExtraFunctor
{
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The user functor: looks through the stacks of the item when it is the object FindEquippedExtraFunctor wants.
struct FindEquippedExtraVisitor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        FindEquippedExtraFunctor& rFind = rFunctor;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rFind.pObject)
        {
            arItem.FUN_140e18e30(rFind);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    FindEquippedExtraFunctor& rFunctor;
};

// The lambda of TESContainer::ForEachContainerObject used in Actor_Magic.cpp: loads a base container entry into the
// scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult FUN_140e16f70(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    FindEquippedExtraFunctor& rFunctor;
};

BSContainer::ForEachResult ContainerObjectLambda::FUN_140e16f70(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        const FindEquippedExtraVisitor kVisitor = { rFunctor };
        eResult = kVisitor(rScratchItem);
    }
    return eResult;
}
}   // namespace f4m_140e16f70

// @f4 0x140e16fe0
namespace f4m_140e16fe0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140e19c10(void*, void*);
int FUN_140e16fe0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140e19c10(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140e16fe0
