// src/f4staging/f4blk_140c60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c61050
namespace f4m_140c61050 {
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_140aa5400(void* self, void* arg);
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458d0898;

extern "C" void FUN_140c61050(void* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x58);
    if (p != nullptr) {
        void* r = FUN_140c6cc60(p);
        if (r != nullptr && r == DAT_1459d6fd0) {
            void* base = DAT_1458d0898;
            FUN_140aa5400(reinterpret_cast<uint8_t*>(base) + 0x70, reinterpret_cast<uint8_t*>(self) + 0xC8);
        }
    }
}
}   // namespace f4m_140c61050

// @f4 0x140c610a0
namespace f4m_140c610a0 {
struct Object;
struct Type_1458d0898;

struct Memberc8_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x58];
	unsigned __int64 u58;
	char pad60[0x68];
	Memberc8_Object kc8;
	unsigned char ud8;
};

struct Member70_Type_1458d0898
{
	char data[0x8];
};

struct Type_1458d0898
{
	char pad00[0x70];
	Member70_Type_1458d0898 k70;
};

extern unsigned __int64 DAT_1459d6fd0;
extern Type_1458d0898* DAT_1458d0898;
unsigned __int64 FUN_140c6cc60(unsigned __int64);
void FUN_140c60d10(Object*);
void FUN_140aa6be0(void*, void*);

void FUN_140c610a0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	if (r0)
	{
	if (apThis->ud8)
	{
	FUN_140c60d10(apThis);
	}
	if (r0 == DAT_1459d6fd0)
	{
	FUN_140aa6be0(&DAT_1458d0898->k70, &apThis->kc8);
	}
	}
	}
}
}   // namespace f4m_140c610a0

// @f4 0x140c61480
namespace f4m_140c61480 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c61480(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61480

// @f4 0x140c61500
namespace f4m_140c61500 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c61500(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61500

// @f4 0x140c61590
namespace f4m_140c61590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c61590(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c61590

// @f4 0x140c615b0
namespace f4m_140c615b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c615b0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c615b0

// @f4 0x140c61600
namespace f4m_140c61600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c61600(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c61600

// @f4 0x140c61650
namespace f4m_140c61650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c61650(ManagedObject* const& object)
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
}   // namespace f4m_140c61650

// @f4 0x140c61710
namespace f4m_140c61710 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0xb8];
	void** pVtableb8;
	char padc0[0x8];
	void** pVtablec8;
};
extern void* DAT_142d189b0[];
extern void* DAT_142c5fba8[];
void FUN_140c4e550(Object* apThis);

Object* FUN_140c61710(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtablec8 = DAT_142d189b0;
	apThis->pVtableb8 = DAT_142c5fba8;
	FUN_140c4e550(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c61710

// @f4 0x140c61830
namespace f4m_140c61830 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c61830(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61830

// @f4 0x140c61880
namespace f4m_140c61880 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c61880 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c61880 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c61880* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c61880* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c61880(void* context, Entry140c61880** item)
{
    EntryManager140c61880* manager = DAT_1458cd0a0;
    Entry140c61880* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c61880

// @f4 0x140c618d0
namespace f4m_140c618d0 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142d2fdb8[];
void FUN_140c4e360(Object* apThis);

Object* FUN_140c618d0(Object* apThis)
{
	FUN_140c4e360(apThis);
	apThis->pVtable = DAT_142d2fdb8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c618d0

// @f4 0x140c61910
namespace f4m_140c61910 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct LightEffect {
    void* volatile vtable;
    uint8_t pad[0x90];
    void* volatile m98;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d2fdb8[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_140c4e360(void*, void*, void*, void*) throw();
void FUN_141b0f450(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

LightEffect* FUN_140c61910(void* apActor, void* apMagicItem, void* apEffectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    LightEffect* obj = (LightEffect*)DAT_1438cc980.Allocate(0xa0, 0, false);
    if (obj)
    {
        FUN_140c4e360(obj, apActor, apMagicItem, apEffectItem);
        obj->vtable = (void*)DAT_142d2fdb8;
        obj->m98 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c61910

// @f4 0x140c619e0
namespace f4m_140c619e0 {
struct TargetNode {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual void vf20() throw() {}
    virtual void vf28() throw() {}
    virtual void vf30() throw() {}
    virtual void vf38() throw() {}
    virtual void vf40() throw() {}
    virtual void vf48() throw() {}
    virtual void vf50() throw() {}
    virtual void vf58() throw() {}
    virtual void vf60() throw() {}
    virtual void vf68() throw() {}
    virtual void vf70() throw() {}
    virtual void vf78() throw() {}
    virtual void vf80() throw() {}
    virtual void vf88() throw() {}
    virtual void vf90() throw() {}
    virtual void vf98() throw() {}
    virtual void vfa0() throw() {}
    virtual void vfa8() throw() {}
    virtual void vfb0() throw() {}
    virtual void vfb8() throw() {}
    virtual void vfc0() throw() {}
    virtual void vfc8() throw() {}
    virtual void vfd0() throw() {}
    virtual void vfd8() throw() {}
    virtual void vfe0() throw() {}
    virtual void vfe8() throw() {}
    virtual void vff0() throw() {}
    virtual void vff8() throw() {}
    virtual void vf100() throw() {}
    virtual void vf108() throw() {}
    virtual void vf110() throw() {}
    virtual void vf118() throw() {}
    virtual void vf120() throw() {}
    virtual void vf128() throw() {}
    virtual void vf130() throw() {}
    virtual void vf138() throw() {}
    virtual void vf140() throw() {}
    virtual void vf148() throw() {}
    virtual void vf150() throw() {}
    virtual void vf158() throw() {}
    virtual void vf160() throw() {}
    virtual void vf168() throw() {}
    virtual void vf170() throw() {}
    virtual void vf178() throw() {}
    virtual void vf180() throw() {}
    virtual void vf188() throw() {}
    virtual void vf190() throw() {}
    virtual void vf198() throw() {}
    virtual void vf1a0() throw() {}
    virtual void vf1a8() throw() {}
    virtual void vf1b0() throw() {}
    virtual void vf1b8() throw() {}
    virtual void vf1c0() throw() {}
    virtual void vf1c8() throw() {}
    virtual void Attach(void* obj, bool flag) throw() {}
};

struct HitEffect {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual TargetNode* GetNode() throw() { return nullptr; }
};

void* FUN_140c6cc60(void* p) throw();
void FUN_140c4fe80(void* self, void* visitor) throw();

extern char DAT_142d2fe98[];
extern char DAT_142d2d348[];

struct AttachLightHitEffectVisitor {
    void* vftable;
    void* unk08;
    HitEffect* unk10;
    bool unk18;

    AttachLightHitEffectVisitor(void* a) : vftable(DAT_142d2fe98), unk08(a), unk10(nullptr), unk18(true) {}
    ~AttachLightHitEffectVisitor() throw() { vftable = DAT_142d2d348; }
};

class ActiveEffect {
public:
    void FUN_140c619e0(void* unused, void* arg3);
};

void ActiveEffect::FUN_140c619e0(void* unused, void* arg3)
{
    void* p58 = *(void**)((uint8_t*)this + 0x58);
    if (p58 && FUN_140c6cc60(p58) && *(void**)((uint8_t*)this + 0x98)) {
        HitEffect* result = nullptr;
        {
            AttachLightHitEffectVisitor visitor(arg3);
            FUN_140c4fe80(this, &visitor);
            if (visitor.unk18) {
                result = visitor.unk10;
            }
        }
        if (result) {
            TargetNode* node = result->GetNode();
            if (node) {
                node->Attach(*(void**)((uint8_t*)this + 0x98), true);
            }
        }
    }
}
}   // namespace f4m_140c619e0

// @f4 0x140c61b70
namespace f4m_140c61b70 {
class MagicTarget;
class LightManager;
class BSLight;
extern LightManager* DAT_146721b70;   // the light manager
void* FUN_142811700(LightManager* manager, BSLight* light);           // finds the light in the manager
void FUN_14280f280(LightManager* manager, BSLight* light, bool flag);  // adds the light
void FUN_140c61e30(void* value);                                       // the actor-side update

// src: reasoned layout from this function: the target actor (a member at +0x110)
struct LightTargetActor {
    uint8_t unk000[0x110];
    uint8_t unk110[8];   // 110
};
class JetpackActor;
JetpackActor* FUN_140c6cc60(MagicTarget* target);  // the target's actor (declared as in this unit's other drafts)

// src: RTTI (.?AVLightEffect@@, an ActiveEffect); fields from this function
struct LightEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
    uint8_t unk60[0x38];
    BSLight* light;        // 98
};

// src: RTTI (slot 5 of LightEffect's vtable); the function's name is not known. With a light, adds it to the light
// manager when the manager lacks it; without one, updates the target actor's +0x110 member.
void FUN_140c61b70(LightEffectView* effect)
{
    if (effect->light) {
        LightManager* manager = DAT_146721b70;
        if (manager && !FUN_142811700(manager, effect->light)) {
            FUN_14280f280(manager, effect->light, true);
        }
    } else if (effect->target) {
        LightTargetActor* actor = reinterpret_cast<LightTargetActor*>(FUN_140c6cc60(effect->target));
        if (actor) {
            FUN_140c61e30(actor->unk110);
        }
    }
}
}   // namespace f4m_140c61b70

// @f4 0x140c61bf0
namespace f4m_140c61bf0 {
class LightEffect;

// src: RTTI (slot 22 of LightEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c61bf0(LightEffect* object)
{
}
}   // namespace f4m_140c61bf0

// @f4 0x140c61c00
namespace f4m_140c61c00 {
struct Object;
struct Result1;
class Type2_48;

struct Object
{
	char pad00[0x48];
	Type2_48* p48;
	char pad50[0x8];
	unsigned __int64 u58;
};

struct Member110_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x110];
	Member110_Result1 k110;
};

class Type2_48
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
	virtual unsigned int V107();
};

extern unsigned __int64 DAT_145aa4388;
void FUN_140c61d70();
Result1* FUN_140c6cc60(unsigned __int64);
void FUN_140c61e30(void*);
void FUN_140eb3dd0(unsigned __int64, unsigned int);

void FUN_140c61c00(Object* apThis)
{
	FUN_140c61d70();
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	Result1* r1 = FUN_140c6cc60(v0);
	Result1* v1 = r1;
	if (v1)
	{
	FUN_140c61e30(&r1->k110);
	}
	}
	unsigned int r3 = apThis->p48->V107();
	if ((unsigned int)r3)
	{
	FUN_140eb3dd0(DAT_145aa4388, 0);
	return;
	}
}
}   // namespace f4m_140c61c00

// @f4 0x140c61c60
namespace f4m_140c61c60 {
// src: PC_PDB_2019 0x140c61c60

class NiAVObject {};
class NiLight {};
class BSLight {};
class TESObjectREFR {
public:
    bool HasSpellEffectLight() const;
};

class Actor;

struct ActorVTable {
    char padding[0x460];
    NiAVObject* (*GetAttachNode)(Actor* actor);
};

class Actor {
public:
    ActorVTable* vtable;
};

struct Owner {};
struct RefObject {};

void AddWeightedReference(Owner* owner, RefObject* ref);

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

template <class T>
class NiPointer {
public:
    NiPointer<T>& operator=(T* value);
    T* ptr;
};

class TESObjectLIGH {
public:
    NiLight* GenDynamic(TESObjectREFR* ref, NiAVObject* node, bool first, bool second, bool third, NiPointer<BSLight>* light, float brightness, bool last);
    char padding[0x1a];
    uint8_t lightType;
};

class EffectSetting {
public:
    char padding[0x78];
    TESObjectLIGH* light;
};

// ActiveEffect's fields are modelled up to the light's target and pointer slots.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char padding[0x58];
    MagicTarget* target;
    char padding2[0x38];
};

class LightEffect : public ActiveEffect {
public:
    NiPointer<NiLight> spPointLight;
protected:
    void AttachLight();
};

extern int DAT_14372d7f0;
extern int DAT_145a6a490;

NiAVObject* FUN_140c620b0(LightEffect* effect, NiAVObject* node);

void LightEffect::AttachLight() {
    MagicTarget* const target = this->target;
    Actor* const actor = target ? target->GetTargetAsActor() : 0;
    if (this->spPointLight.ptr) {
        return;
    }
    if (!actor) {
        return;
    }
    if (reinterpret_cast<TESObjectREFR*>(actor)->HasSpellEffectLight()) {
        return;
    }
    if (DAT_145a6a490 > DAT_14372d7f0) {
        return;
    }
    EffectSetting* const setting = this->QEffectSetting();
    TESObjectLIGH* const light = setting->light;
    if (!light) {
        return;
    }
    if (light->lightType != 0x22) {
        return;
    }
    NiAVObject* const parent = actor->vtable->GetAttachNode(actor);
    NiAVObject* const node = FUN_140c620b0(this, parent);
    if (!node) {
        return;
    }
    NiLight* const newLight = light->GenDynamic(reinterpret_cast<TESObjectREFR*>(actor), node, true, true, false, 0, 0.0f, false);
    this->spPointLight = newLight;
    AddWeightedReference(reinterpret_cast<Owner*>(actor), reinterpret_cast<RefObject*>(this->spPointLight.ptr));
    ++DAT_145a6a490;
}
}   // namespace f4m_140c61c60

// @f4 0x140c61d70
namespace f4m_140c61d70 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_145a6a490[];
extern unsigned char DAT_145ac64f0[];
extern unsigned char DAT_146721b70[];
__int64 FUN_140c6cc60(__int64);
void FUN_140d58ae0(__int64, __int64);
void FUN_140d5f8f0(__int64, __int64, int, unsigned char);
void FUN_14280fd90(__int64, __int64);

void FUN_140c61d70(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 value2;
    __int64 value4;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value5;
    int value6;
    __int64 value = *(__int64*)((char*)obj + 0x58);
    if (value != 0) {
        value2 = FUN_140c6cc60(value);
    } else {
        value2 = 0;
    }
    __int64 value3 = *(__int64*)((char*)obj + 0x98);
    if (value3 != 0) {
        value4 = *(__int64*)DAT_146721b70;
        if (value4 != 0) {
            FUN_14280fd90(value4, value3);
        }
        ptr = *(__int64*)((char*)obj + 0x98);
        if (*(__int64*)((char*)ptr + 0x28) != 0) {
            FUN_140d58ae0(*(__int64*)DAT_145ac64f0, ptr);
        }
        if (value2 != 0) {
            FUN_140d5f8f0(*(__int64*)DAT_145ac64f0, value2, 0, 1);
        }
        ptr2 = *(__int64*)((char*)obj + 0x98);
        if (ptr2 != 0) {
            *(__int64*)((char*)obj + 0x98) = 0;
            value6 = _InterlockedDecrement((long*)((char*)ptr2 + 8));
            if (value6 == 0) {
                ((VObject*)ptr2)->Unk_01();
            }
        }
        value5 = (unsigned int)*(int*)DAT_145a6a490 - 1;
        *(int*)DAT_145a6a490 = (int)value5 < 0 ? 0 : value5;
    }
}
}   // namespace f4m_140c61d70

// @f4 0x140c61e30
namespace f4m_140c61e30 {
class ActiveEffect;

// src: reasoned name from the array layout and traversal counter.
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActiveEffect** begin() const
    {
        ActiveEffect** position = nullptr;
        if (size)
            position = static_cast<ActiveEffect**>(data);
        return position;
    }

    ActiveEffect** end() const
    {
        if (!size)
            return nullptr;
        return static_cast<ActiveEffect**>(data) + size;
    }
};

struct ActiveEffectList {
    ActiveEffectArray effects;
    uint8_t traversalCount;
};

// src: RTTI (class name), reasoned names for the virtual interface.
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void TargetSlot1();
    virtual void TargetSlot2();
    virtual void TargetSlot3();
    virtual void TargetSlot4();
    virtual void TargetSlot5();
    virtual void TargetSlot6();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI (class name), reasoned names for the observed effect state.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint64_t soundHandle;
    uint64_t soundState;
    void* hitEffect;
    uint64_t casterHandle;
    void* spell;
    void* effect;
    MagicTarget* target;
    void* source;
    void* conditionState;
    void* referenceEffectController;
    uint64_t controllerStateA;
    uint64_t controllerStateB;
    uint64_t controllerStateC;
    uint64_t controllerStateD;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
};

// src: RTTI.
class LightEffect : public ActiveEffect {
};

// src: RTTI (class name), reasoned name for the effect archetype.
class EffectSetting {
public:
    enum Archetype {
        kLight = 12
    };

    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    const void* nameVtable;
    const char* fullName;
    const void* menuDisplayVtable;
    void* menuDisplayObject;
    const void* keywordVtable;
    const void* keywordInterfaceVtable;
    void* keywords;
    uint64_t keywordCount;
    void* keywordData;
    void* filterValidationFunction;
    void* filterValidationItem;
    uint32_t effectFlags;
    float baseCost;
    void* associatedForm;
    uint32_t associatedSkill;
    uint32_t resistVariable;
    uint32_t numCounterEffects;
    void* castingLight;
    float taperWeight;
    void* hitShader;
    void* enchantShader;
    uint32_t minimumSkill;
    uint32_t spellmakingArea;
    float spellmakingCastingTime;
    float taperCurve;
    float taperDuration;
    float secondActorValueWeight;
    Archetype archetype;
};

EffectSetting* FUN_140c4eb80(ActiveEffect* effect);
float FUN_140c4eb90(LightEffect* effect);
void FUN_140c61c60(LightEffect* effect);
void FUN_140c61d70(LightEffect* effect);

// src: reasoned name from the selection of the strongest light effect.
void UpdateStrongestLightEffect(MagicTarget* target)
{
    if (!target)
        return;

    LightEffect* strongest = nullptr;
    ActiveEffectList* list = target->GetActiveEffectList();
    if (!list)
        return;

    ++list->traversalCount;
    ActiveEffect** first = list->effects.begin();
    ActiveEffect** last = list->effects.end();
    for (ActiveEffect** current = first; current != last; ++current) {
        if (*current && FUN_140c4eb80(*current)->archetype == EffectSetting::kLight &&
            !(static_cast<uint8_t>((*current)->flags >> 18) & 1)) {
            LightEffect* light = dynamic_cast<LightEffect*>(*current);
            if (strongest) {
                const float strongestMagnitude = FUN_140c4eb90(strongest);
                const float lightMagnitude = FUN_140c4eb90(light);
                if (strongestMagnitude >= lightMagnitude) {
                    FUN_140c61d70(light);
                    continue;
                }
                FUN_140c61d70(strongest);
            }
            strongest = light;
        }
    }
    --list->traversalCount;

    if (strongest)
        FUN_140c61c60(strongest);
}
}   // namespace f4m_140c61e30

// @f4 0x140c61f70
namespace f4m_140c61f70 {
// Finishes loading a light effect from a save game: the base effect's own step, then the effect's virtual at
// +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types; virtual slots that no allowed source names are named by their
// vtable offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();

    void FUN_140c4fa00(BGSLoadFormBuffer* buffer);   // ActiveEffect's own step of this virtual
};

// src: RTTI (LightEffect)
class LightEffect : public ActiveEffect
{
public:
    void FUN_140c61f70(BGSLoadFormBuffer* buffer);
};

void LightEffect::FUN_140c61f70(BGSLoadFormBuffer* buffer)
{
    ActiveEffect::FUN_140c4fa00(buffer);
    unknown0B0();
}
}   // namespace f4m_140c61f70

// @f4 0x140c61fa0
namespace f4m_140c61fa0 {
void FUN_140c4fa80(void *effect);
void FUN_140c61d70(void *effect);

void FUN_140c61fa0(void *effect)
{
    FUN_140c4fa80(effect);
    FUN_140c61d70(effect);
}
}   // namespace f4m_140c61fa0

// @f4 0x140c61fd0
namespace f4m_140c61fd0 {
// addr: 0x140c61fd0
// src: Fallout 4 PC_PDB_2019 0x140c61fd0 (CheckLightTarget); RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_140c61fd0 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct MagicTarget_140c61fd0 {
    void* vtbl;
};

struct Actor_140c61fd0 {
    char pad00[0x20];
    BSHandleRefObject_140c61fd0 handleRef;
    char pad30[0xe0];
    MagicTarget_140c61fd0 magicTarget;
};

template <class T>
struct NiPointer_140c61fd0 {
    T* m_pObject;

    ~NiPointer_140c61fd0() throw() {
        if (m_pObject) {
            BSHandleRefObject_140c61fd0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle_140c61fd0 {
    uint32_t handle;
};

struct MagicItem_140c61fd0 {
    virtual void V000();
    char pad[1];
};

struct MagicItemVtbl_140c61fd0 {
    void* slots[0x6b];
    int (*GetLightType)(MagicItem_140c61fd0* self);
};

struct CheckTargetArgs_140c61fd0 {
    MagicTarget_140c61fd0* pTarget;
    Actor_140c61fd0* pCaster;
    float fMagnitude;
    void* pEffectSetting;
    MagicItem_140c61fd0* pSpell;
};

struct PlayerCharacter_140c61fd0 {
    char pad000[0xbb8];
    BSPointerHandle_140c61fd0 lightTarget;
};

extern PlayerCharacter_140c61fd0* DAT_145aa4388;

// MagicTarget::GetTargetAsActor
Actor_140c61fd0* FUN_140c6cc60(MagicTarget_140c61fd0* self) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const BSPointerHandle_140c61fd0& handle, Actor_140c61fd0*& out) throw();
// MagicTarget::Dispel
void FUN_140c6b820(MagicTarget_140c61fd0* self, int archetype, Actor_140c61fd0* caster) throw();
// PlayerCharacter::SetLightTarget
void FUN_140eb3dd0(PlayerCharacter_140c61fd0* self, Actor_140c61fd0* actor) throw();

bool FUN_140c61fd0(CheckTargetArgs_140c61fd0& arArgs) {
    Actor_140c61fd0* pActor = arArgs.pTarget ? FUN_140c6cc60(arArgs.pTarget) : 0;
    if (pActor && (*(MagicItemVtbl_140c61fd0**)arArgs.pSpell)->GetLightType(arArgs.pSpell)) {
        BSPointerHandle_140c61fd0 handle = DAT_145aa4388->lightTarget;
        NiPointer_140c61fd0<Actor_140c61fd0> spcurrentLightTarget;
        {
            Actor_140c61fd0* pRaw = 0;
            FUN_140023870(handle, pRaw);
            spcurrentLightTarget.m_pObject = pRaw;
        }
        if (spcurrentLightTarget.m_pObject) {
            FUN_140c6b820(&spcurrentLightTarget.m_pObject->magicTarget, 12, arArgs.pCaster);
        }
        if (spcurrentLightTarget.m_pObject != pActor) {
            FUN_140eb3dd0(DAT_145aa4388, pActor);
        }
    }
    return pActor != 0;
}
}   // namespace f4m_140c61fd0
