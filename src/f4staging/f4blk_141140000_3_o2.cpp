// src/f4staging/f4blk_141140000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411430f0
namespace f4m_1411430f0 {
void FUN_1411445b0(void* apThis);

void* FUN_1411430f0(void* apThis)
{
	FUN_1411445b0(apThis);
	return apThis;
}
}   // namespace f4m_1411430f0

// @f4 0x141143230
namespace f4m_141143230 {
void FUN_1411445b0(void* apThis);

void* FUN_141143230(void* apThis)
{
	FUN_1411445b0(apThis);
	return apThis;
}
}   // namespace f4m_141143230

// @f4 0x141143250
namespace f4m_141143250 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d6f588[];
void FUN_1410cb900();

Object* FUN_141143250(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d6f588;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = apArg1->u10;
	apThis->u40 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141143250

// @f4 0x1411432b0
namespace f4m_1411432b0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d6f648[];
void FUN_1410cb900();

Object* FUN_1411432b0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d6f648;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411432b0

// @f4 0x141143300
namespace f4m_141143300 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d6f5e8[];
void FUN_1410cb900();

Object* FUN_141143300(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d6f5e8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141143300

// @f4 0x141143350
namespace f4m_141143350 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d6eb08;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141143350(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d6eb08;
    return object;
}
}   // namespace f4m_141143350

// @f4 0x141143380
namespace f4m_141143380 {
struct DispatchObject141143380 { const void* dispatch; };
extern const char DAT_142d6f2e8[];
void FUN_1410cb900(DispatchObject141143380* self);

DispatchObject141143380* FUN_141143380(DispatchObject141143380* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6f2e8;
    return self;
}
}   // namespace f4m_141143380

// @f4 0x1411433b0
namespace f4m_1411433b0 {
extern void* DAT_142d6ec28[];
void FUN_1410cb900(void* apThis);

void** FUN_1411433b0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d6ec28;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411433b0

// @f4 0x1411433f0
namespace f4m_1411433f0 {
extern void* DAT_142d6f288[];
void FUN_1410cb900(void* apThis);

void** FUN_1411433f0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d6f288;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411433f0

// @f4 0x141143430
namespace f4m_141143430 {
extern void* DAT_142d6efe8[];
void FUN_1410cb900(void* apThis);

void** FUN_141143430(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d6efe8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141143430

// @f4 0x141143470
namespace f4m_141143470 {
extern void* DAT_142d6f3a8[];
void FUN_1410cb900(void* apThis);

void** FUN_141143470(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d6f3a8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141143470

// @f4 0x1411434b0
namespace f4m_1411434b0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d6ef88[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float(CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d6ef88;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411434b0

// @f4 0x1411434f0
namespace f4m_1411434f0 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d6f168;

struct CombatBehaviorTreeNodeObject2_1411434f0 {
    void* vtable;
    uint64_t unk08[4];
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" CombatBehaviorTreeNodeObject2_1411434f0* FUN_1411434f0(
    CombatBehaviorTreeNodeObject2_1411434f0* self, uint32_t* value, uint8_t* flag)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d6f168;
    self->unk28 = *value;
    self->unk2c = *flag;
    return self;
}
}   // namespace f4m_1411434f0

// @f4 0x141143540
namespace f4m_141143540 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Arg2
{
	unsigned int u0;
};

extern void* DAT_142d6f468[];
void FUN_1410cb900();

Object* FUN_141143540(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d6f468;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_141143540

// @f4 0x141143590
namespace f4m_141143590 {
struct DispatchObject141143590 { const void* dispatch; };
extern const char DAT_142d6ef28[];
void FUN_1410cb900(DispatchObject141143590* self);

DispatchObject141143590* FUN_141143590(DispatchObject141143590* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ef28;
    return self;
}
}   // namespace f4m_141143590

// @f4 0x1411435c0
namespace f4m_1411435c0 {
struct DispatchObject1411435c0 { const void* dispatch; };
extern const char DAT_142d6eda8[];
void FUN_1410cb900(DispatchObject1411435c0* self);

DispatchObject1411435c0* FUN_1411435c0(DispatchObject1411435c0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6eda8;
    return self;
}
}   // namespace f4m_1411435c0

// @f4 0x1411435f0
namespace f4m_1411435f0 {
struct DispatchObject1411435f0 { const void* dispatch; };
extern const char DAT_142d6ece8[];
void FUN_1410cb900(DispatchObject1411435f0* self);

DispatchObject1411435f0* FUN_1411435f0(DispatchObject1411435f0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ece8;
    return self;
}
}   // namespace f4m_1411435f0

// @f4 0x141143620
namespace f4m_141143620 {
struct DispatchObject141143620 { const void* dispatch; };
extern const char DAT_142d6ee68[];
void FUN_1410cb900(DispatchObject141143620* self);

DispatchObject141143620* FUN_141143620(DispatchObject141143620* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ee68;
    return self;
}
}   // namespace f4m_141143620

// @f4 0x141143650
namespace f4m_141143650 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f528[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141143650();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141143650()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6f528;
    return this;
}
}   // namespace f4m_141143650

// @f4 0x141143680
namespace f4m_141143680 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
};

class CombatBehaviorHide;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorHide@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObject();
    virtual ~CombatBehaviorTreeNodeObject();
};

template <>
CombatBehaviorTreeNodeObject<CombatBehaviorHide>::CombatBehaviorTreeNodeObject()
{
}
}   // namespace f4m_141143680

// @f4 0x1411436b0
namespace f4m_1411436b0 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
};

class CombatBehaviorPanic;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorPanic@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObject();
    virtual ~CombatBehaviorTreeNodeObject();
};

template <>
CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::CombatBehaviorTreeNodeObject()
{
}
}   // namespace f4m_1411436b0

// @f4 0x1411436e0
namespace f4m_1411436e0 {
struct DispatchObject1411436e0 { const void* dispatch; };
extern const char DAT_142d6f0a8[];
void FUN_1410cb900(DispatchObject1411436e0* self);

DispatchObject1411436e0* FUN_1411436e0(DispatchObject1411436e0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6f0a8;
    return self;
}
}   // namespace f4m_1411436e0

// @f4 0x141143710
namespace f4m_141143710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f348[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141143710();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141143710()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6f348;
    return this;
}
}   // namespace f4m_141143710

// @f4 0x141143740
namespace f4m_141143740 {
struct DispatchObject141143740 { const void* dispatch; };
extern const char DAT_142d6f108[];
void FUN_1410cb900(DispatchObject141143740* self);

DispatchObject141143740* FUN_141143740(DispatchObject141143740* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6f108;
    return self;
}
}   // namespace f4m_141143740

// @f4 0x141143770
namespace f4m_141143770 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6eec8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141143770();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141143770()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6eec8;
    return this;
}
}   // namespace f4m_141143770

// @f4 0x1411437a0
namespace f4m_1411437a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6ed48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411437a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411437a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6ed48;
    return this;
}
}   // namespace f4m_1411437a0

// @f4 0x1411437d0
namespace f4m_1411437d0 {
struct DispatchObject1411437d0 { const void* dispatch; };
extern const char DAT_142d6ec88[];
void FUN_1410cb900(DispatchObject1411437d0* self);

DispatchObject1411437d0* FUN_1411437d0(DispatchObject1411437d0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ec88;
    return self;
}
}   // namespace f4m_1411437d0

// @f4 0x141143800
namespace f4m_141143800 {
struct DispatchObject141143800 { const void* dispatch; };
extern const char DAT_142d6ee08[];
void FUN_1410cb900(DispatchObject141143800* self);

DispatchObject141143800* FUN_141143800(DispatchObject141143800* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ee08;
    return self;
}
}   // namespace f4m_141143800

// @f4 0x141143830
namespace f4m_141143830 {
struct DispatchObject141143830 { const void* dispatch; };
extern const char DAT_142d6f4c8[];
void FUN_1410cb900(DispatchObject141143830* self);

DispatchObject141143830* FUN_141143830(DispatchObject141143830* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6f4c8;
    return self;
}
}   // namespace f4m_141143830

// @f4 0x141143860
namespace f4m_141143860 {
struct DispatchObject141143860 { const void* dispatch; };
extern const char DAT_142d6f1c8[];
void FUN_1410cb900(DispatchObject141143860* self);

DispatchObject141143860* FUN_141143860(DispatchObject141143860* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6f1c8;
    return self;
}
}   // namespace f4m_141143860

// @f4 0x141143890
namespace f4m_141143890 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f408[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141143890();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141143890()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6f408;
    return this;
}
}   // namespace f4m_141143890

// @f4 0x1411438c0
namespace f4m_1411438c0 {
struct DispatchObject1411438c0 { const void* dispatch; };
extern const char DAT_142d6eb68[];
void FUN_1410cb900(DispatchObject1411438c0* self);

DispatchObject1411438c0* FUN_1411438c0(DispatchObject1411438c0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6eb68;
    return self;
}
}   // namespace f4m_1411438c0

// @f4 0x1411438f0
namespace f4m_1411438f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f048[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411438f0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411438f0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6f048;
    return this;
}
}   // namespace f4m_1411438f0

// @f4 0x141143930
namespace f4m_141143930 {
extern void* DAT_142d6e038[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void FUN_141001360(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* FUN_14088d9d0();  // the registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* FUN_141143930(CombatBlackboardKeyView_AITimeStamp* key)
{
    FUN_141001360(key);
    key->vtable = DAT_142d6e038;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), key);
    DAT_146a8c9c0 = saved;
    return key;
}
}   // namespace f4m_141143930

// @f4 0x1411439a0
namespace f4m_1411439a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6dfe8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411439a0();
};
// Base class constructor.
void FUN_141001360(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411439a0()
{
    FUN_141001360(this);
    vftable = DAT_142d6dfe8;
    return this;
}
}   // namespace f4m_1411439a0

// @f4 0x1411439d0
namespace f4m_1411439d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    Object3* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    void* m1d0;
    float m1d8;
    float m1dc;
    float m1e0;
    int m1e4;
};

struct Object2
{
    Object4* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    int m18;
    unsigned char m1c;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142d6f748[];

void FUN_1411e6950(void*);
void FUN_1411ecd60(Object2*, void*);
float FUN_1409b9eb0(void*);
}

void* FUN_1411439d0(Object* apArg1)
{
    FUN_1411e6950(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1d8 = DAT_145c08da0;
    apArg1->m1dc = DAT_145c08da4;
    apArg1->m1e0 = DAT_145c08da8;
    (&apArg1->m1e4)[0] = 0;

    Object2* sub = (Object2*)((uint8_t*)apArg1 + 0x1e8);
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0;
    sub->m1c = 0;
    sub->m10 = 0x10000;

    Object3* goalPolicy = apArg1->m170;
    apArg1->m0 = DAT_142d6f748;
    unsigned char result2 = goalPolicy->vf8(apArg1);
    if (result2 == 0)
        apArg1->m1c8 = 2;

    apArg1->m1d0 = apArg1;
    FUN_1411ecd60(sub, apArg1);

    Object4* pathBuilder = sub->m0;
    void* request = pathBuilder->m170;
    float result4 = FUN_1409b9eb0(request);

    sub->m1c = 0;
    (*(float*)&sub->m18) = result4;
    return apArg1;
}
}   // namespace f4m_1411439d0

// @f4 0x141143b60
namespace f4m_141143b60 {
class CombatNavmeshSearchBase_FUN_1411439d0 {
public:
    CombatNavmeshSearchBase_FUN_1411439d0();
    virtual ~CombatNavmeshSearchBase_FUN_1411439d0();
    char pad[0x40];
};

class CombatPathingGoalPolicyFlee {};
class CombatPathingSearchPolicyStandard {};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchTunnel : public CombatNavmeshSearchBase_FUN_1411439d0 {
public:
    CombatNavmeshSearchTunnel();
    virtual ~CombatNavmeshSearchTunnel();
};

template <>
CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel()
{
}
}   // namespace f4m_141143b60

// @f4 0x141143b90
namespace f4m_141143b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6f6a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141143b90();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141143b90()
{
    FUN_1411e6330(this);
    vftable = DAT_142d6f6a8;
    return this;
}
}   // namespace f4m_141143b90

// @f4 0x141143da0
namespace f4m_141143da0 {
uint64_t FUN_140860220(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142d5b178[];

uint64_t FUN_141143da0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_140860220(arg1, arg2, arg5);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = value261;
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value361)->value);
    }
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = value481;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = value591;
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    if (!(value701 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = value701;
    const uint64_t value901 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe8) = value901;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg3 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = value1011;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arg3 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = value1121;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5b178);
    return arg1;
}
}   // namespace f4m_141143da0

// @f4 0x141143e40
namespace f4m_141143e40 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.
class CombatPathDestinationNone;

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141143e40

// @f4 0x141143ee0
namespace f4m_141143ee0 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;

class CombatCoveredPath;

template <class Path>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    void* pSharedPath08;
    uint8_t aucPathData[0xd0 - 0x10];
};

class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : pRequester(0), pTarget(0), kGoalLocation(DAT_145c08da0), uiGoalFlags(0), pPathRequest(0), pPathResult(0),
          uiSearchFlags(0x10000), bComplete(false)
    {
    }

    void* pRequester;
    void* pTarget;
    NiPoint3 kGoalLocation;
    uint32_t uiGoalFlags;
    void* pPathRequest;
    void* pPathResult;
    uint32_t uiSearchFlags;
    bool bComplete;
};

class CombatPathDestinationNone
{
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141143ee0
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>,
            CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
            CombatPathDestinationNone>::CombatPathT()
{
}
}   // namespace f4m_141143ee0

// @f4 0x141143f70
namespace f4m_141143f70 {
extern "C" long _InterlockedIncrement(volatile long* addend);

struct RefCounted {
    void** vtable;
    long refCount;
};

// src: PDB 1.10.155
struct CombatPathingGoalPolicyFindCover {
    void* pSearch;
    RefCounted* spCoverSearch;
};

// src: PDB 1.10.155
struct CombatPathingSearchPolicyStandard {
    void* pSearch;
    void* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155
struct CombatPathRequestFindCover {
    void* spRequest;
    CombatPathingGoalPolicyFindCover GoalData;
    CombatPathingSearchPolicyStandard SearchData;
};

// src: PDB 1.10.155
struct CombatPathFindCover {
    void* __vftable;
    char pad00[0x90];
    void* spRequest;
    void* pGoalSearch;
    RefCounted* spCoverSearch;
    CombatPathingSearchPolicyStandard SearchData;
};

void FUN_140860350(void* apSharedPath, void* apActor, __int64 aParameters);
extern const unsigned char DAT_142d5b078[];

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<...>,CombatPathDestinationNone>
//   ::CombatPathT<...>  // src: PDB 1.10.155
void* FUN_141143f70(CombatPathFindCover* apThis, void* apActor,
                    const CombatPathRequestFindCover* arRequest, const void* arDestination,
                    __int64 aParameters)
{
    FUN_140860350(apThis, apActor, aParameters);

    apThis->spRequest = arRequest->spRequest;
    if (arRequest->spRequest)
        _InterlockedIncrement(&((RefCounted*)arRequest->spRequest)->refCount);

    apThis->pGoalSearch = arRequest->GoalData.pSearch;

    apThis->spCoverSearch = arRequest->GoalData.spCoverSearch;
    RefCounted* coverSearch = arRequest->GoalData.spCoverSearch;
    if (coverSearch)
        _InterlockedIncrement(&coverSearch->refCount);
    apThis->spCoverSearch = coverSearch;

    apThis->SearchData = arRequest->SearchData;

    apThis->__vftable = (void*)DAT_142d5b078;
    return apThis;
}
}   // namespace f4m_141143f70
