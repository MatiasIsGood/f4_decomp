// src/f4staging/f4blk_141c70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70050
namespace f4m_141c70050 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned char u3c;
};
extern void* DAT_142e294b8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c70050(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e294b8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0;
	return apThis;
}
}   // namespace f4m_141c70050

// @f4 0x141c700a0
namespace f4m_141c700a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6fe70();

void FUN_141c700a0(void)
{
    FUN_141c6fe70();
    return;
}
}   // namespace f4m_141c700a0

// @f4 0x141c700b0
namespace f4m_141c700b0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_142e294b8[];extern void* DAT_142c4cc38[];extern long DAT_145c08e70;typedef void(*DeleteKeys)(void*);extern DeleteKeys DAT_145c0b360[];struct Object{void* vtable;void* field08;void* field10;void* first;int firstType;unsigned field24;void* field28;void* second;int secondType;unsigned field3c;Object* FUN_141c700b0(unsigned);};Object* Object::FUN_141c700b0(unsigned flags){vtable=DAT_142e294b8;if(first)DAT_145c0b360[firstType](first);if(second)(DAT_145c0b360+30)[secondType](second);vtable=DAT_142c4cc38;_InterlockedDecrement(&DAT_145c08e70);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_141c700b0

// @f4 0x141c70160
namespace f4m_141c70160 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c088;

class NiPSysEmitterCtlrData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterCtlrData::GetRTTI() const
{
    return &DAT_145c0c088;
}
}   // namespace f4m_141c70160

// @f4 0x141c70170
namespace f4m_141c70170 {
// src: PC_PDB_2019 0x141c70170

extern "C" char __ImageBase;

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOKEY = 0,
        LINEAR,
        BEZIER,
        HERMITE,
        SPLINE,
        CONSTANT
    };
};

class NiFloatKey
{
public:
    float m_fTime;
    float m_fValue;
};

typedef void (*DeleteKeysFn)(NiFloatKey*);

class NiPSysEmitterCtlrData
{
public:
    uint64_t m_akPad[2];
    unsigned int m_uiNumBirthRateKeys;
    NiFloatKey* m_pkBirthRateKeys;
    NiAnimationKey::KeyType m_eBirthRateKeyType;
    unsigned char m_ucBirthRateSize;

    void ReplaceBirthRateKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys,
                              NiAnimationKey::KeyType eType);
};

void NiPSysEmitterCtlrData::ReplaceBirthRateKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys,
                                                NiAnimationKey::KeyType eType)
{
    uint8_t* base = (uint8_t*)&__ImageBase;

    if (m_pkBirthRateKeys)
    {
        ((DeleteKeysFn*)(base + 0x5c0b360))[m_eBirthRateKeyType](m_pkBirthRateKeys);
    }

    if (pkKeys && uiNumKeys)
    {
        m_ucBirthRateSize = base[0x5c0b7e0 + eType];
        m_uiNumBirthRateKeys = uiNumKeys;
        m_pkBirthRateKeys = pkKeys;
        m_eBirthRateKeyType = eType;
    }
    else
    {
        m_uiNumBirthRateKeys = 0;
        m_pkBirthRateKeys = 0;
        m_eBirthRateKeyType = NiAnimationKey::NOKEY;
        m_ucBirthRateSize = 0;
    }
}
}   // namespace f4m_141c70170

// @f4 0x141c70200
namespace f4m_141c70200 {
class NiBoolKey;
class NiPSysEmitterCtlrData;
namespace NiAnimationKey {
enum KeyType {};
}
class NiPSysEmitterCtlrData {
public:
    void ReplaceEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t DAT_145c0b360;
extern uint8_t DAT_145c0b7fe;

// src: PC_PDB_2019 0x141c70200
void NiPSysEmitterCtlrData::ReplaceEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x30) != 0) {
        (*(void (**)(int64_t))(&DAT_145c0b360 + (int64_t)*(int *)(self + 0x38) * 8))(*(int64_t *)(self + 0x30));
    }
    if (!((a1 == (uint8_t *)0x0) || (uiNumKeys == 0))) {
        w_NVar1.v = *(uint8_t *)(&DAT_145c0b7fe + (int)a3);
        *(uint32_t *)(self + 0x28) = uiNumKeys;
        *(uint8_t **)(self + 0x30) = a1;
        *(uint32_t *)(self + 0x38) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 0x30) = 0;
    }
    self[0x3c] = w_NVar1.v;
    return;
}
}   // namespace f4m_141c70200

// @f4 0x141c70290
namespace f4m_141c70290 {
// NiPSysEmitterDeclinationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29628;  // NiPSysEmitterDeclinationCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70290
{
	explicit ContextSave_FUN_141c70290(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c70290(NiPSysEmitterDeclinationCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70290 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterDeclinationCtlr), 0, false);
	NiPSysEmitterDeclinationCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterDeclinationCtlr*)memory;
		clone->vtbl = &DAT_142e29628;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70290

// @f4 0x141c70370
namespace f4m_141c70370 {
void FUN_141c7fed0();

void FUN_141c70370(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c70370

// @f4 0x141c70380
namespace f4m_141c70380 {
void FUN_141c7ff10();

void FUN_141c70380(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c70380

// @f4 0x141c70390
namespace f4m_141c70390 {
// src: PC_PDB_2019 0x141c70390
class NiObject;

class NiPSysModifierFloatCtlr
{
public:
    virtual bool FUN_141c7ffc0(NiObject* pkObject);
};

class NiPSysEmitterDeclinationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x141c70390
bool NiPSysEmitterDeclinationCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::FUN_141c7ffc0(pkObject);
}
}   // namespace f4m_141c70390

// @f4 0x141c703a0
namespace f4m_141c703a0 {
void FUN_141c7ffd0();

void FUN_141c703a0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c703a0

// @f4 0x141c703b0
namespace f4m_141c703b0 {
void FUN_141c7ffe0();

void FUN_141c703b0(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c703b0

// @f4 0x141c70470
namespace f4m_141c70470 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c70470();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c70470()
{
    FUN_141c801f0(this);
    vftable = DAT_142e29628;
    return this;
}
}   // namespace f4m_141c70470

// @f4 0x141c704a0
namespace f4m_141c704a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c704a0();
};
// Base class constructor.
void FUN_141c80240(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c704a0()
{
    FUN_141c80240(this);
    vftable = DAT_142e29628;
    return this;
}
}   // namespace f4m_141c704a0

// @f4 0x141c704d0
namespace f4m_141c704d0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct PSysCtlrRTTI {
    const char* name;
    const PSysCtlrRTTI* base;
};

// src: modding community (Gamebryo NiPSysModifier: GetRTTI is vtable slot 2, its name at +0x10)
class PSysCtlrModifier {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const PSysCtlrRTTI* GetRTTI();  // slot 2

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysCtlrModifierNode {
    PSysCtlrModifierNode* next;      // 00
    PSysCtlrModifierNode* previous;  // 08
    PSysCtlrModifier* element;       // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline PSysCtlrModifier* const& GetNext(PSysCtlrModifierNode*& position)
{
    PSysCtlrModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct PSysCtlrSystem {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysCtlrModifierNode* modifiers;  // 170
};

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline PSysCtlrModifier* GetModifierByName(PSysCtlrSystem* system, const char* const& name)
{
    PSysCtlrModifierNode* position = system->modifiers;
    while (position) {
        PSysCtlrModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const PSysCtlrRTTI* rtti, PSysCtlrModifier* object)
{
    if (!object) {
        return false;
    }
    for (const PSysCtlrRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

extern PSysCtlrRTTI DAT_145c0be60;  // NiPSysEmitter::ms_RTTI

// src: RTTI (.?AVNiPSysEmitterDeclinationCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysEmitterDeclinationCtlrView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* modifierName;  // 50
};

bool FUN_141c64c50(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysEmitterDeclinationCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysEmitter.
bool InterpTargetIsCorrectType(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target)
{
    if (!FUN_141c64c50(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&DAT_145c0be60, modifier);
}
}   // namespace f4m_141c704d0

// @f4 0x141c70570
namespace f4m_141c70570 {
struct Inner_141c70570
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c70570
{
    void FUN_141c70570(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70570* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70570::FUN_141c70570(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70570

// @f4 0x141c70580
namespace f4m_141c70580 {
// FUN_141c70580: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70580 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t unk38;  // 38
    float    value;  // 3C
};

struct Object_141c70580 {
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
    Inner_141c70580* inner;  // 58

    void FUN_141c70580(float a_value);
};

void Object_141c70580::FUN_141c70580(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70580

// @f4 0x141c70590
namespace f4m_141c70590 {
void FUN_141c703c0();

void FUN_141c70590(void)
{
    FUN_141c703c0();
    return;
}
}   // namespace f4m_141c70590

// @f4 0x141c705a0
namespace f4m_141c705a0 {
void FUN_141c64950();

void FUN_141c705a0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c705a0

// @f4 0x141c705b0
namespace f4m_141c705b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c705b0(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c705b0

// @f4 0x141c70620
namespace f4m_141c70620 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c0a0;

class NiPSysEmitterDeclinationCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterDeclinationCtlr::GetRTTI() const
{
    return &DAT_145c0c0a0;
}
}   // namespace f4m_141c70620

// @f4 0x141c70630
namespace f4m_141c70630 {
struct Self141c70630 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; int f038;
    float value;
};

// src: reasoned - float accessor at offset 0x3c
void FUN_141c70630(Self141c70630* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c70630

// @f4 0x141c70640
namespace f4m_141c70640 {
// NiPSysEmitterDeclinationVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29868;  // NiPSysEmitterDeclinationVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70640
{
	explicit ContextSave_FUN_141c70640(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c70640(NiPSysEmitterDeclinationVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70640 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterDeclinationVarCtlr), 0, false);
	NiPSysEmitterDeclinationVarCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterDeclinationVarCtlr*)memory;
		clone->vtbl = &DAT_142e29868;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70640

// @f4 0x141c70720
namespace f4m_141c70720 {
void FUN_141c7fed0();

void FUN_141c70720(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c70720

// @f4 0x141c70730
namespace f4m_141c70730 {
void FUN_141c7ff10();

void FUN_141c70730(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c70730

// @f4 0x141c70740
namespace f4m_141c70740 {
void FUN_141c7ffc0();

void FUN_141c70740(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c70740

// @f4 0x141c70750
namespace f4m_141c70750 {
void FUN_141c7ffd0();

void FUN_141c70750(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c70750

// @f4 0x141c70760
namespace f4m_141c70760 {
void FUN_141c7ffe0();

void FUN_141c70760(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c70760

// @f4 0x141c70820
namespace f4m_141c70820 {
struct DispatchObject141c70820 { const void* dispatch; };
extern const char DAT_142e29868[];
void FUN_141c801f0(DispatchObject141c70820* self);

DispatchObject141c70820* FUN_141c70820(DispatchObject141c70820* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e29868;
    return self;
}
}   // namespace f4m_141c70820

// @f4 0x141c70850
namespace f4m_141c70850 {
struct DispatchObject141c70850 { const void* dispatch; };
extern const char DAT_142e29868[];
void FUN_141c80240(DispatchObject141c70850* self);

DispatchObject141c70850* FUN_141c70850(DispatchObject141c70850* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e29868;
    return self;
}
}   // namespace f4m_141c70850

// @f4 0x141c70880
namespace f4m_141c70880 {
extern "C" extern const void* DAT_145c0be60[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool FUN_141c64c50(Host* self, Arg2* arg2);

bool FUN_141c70880(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0be60) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c70880

// @f4 0x141c70920
namespace f4m_141c70920 {
struct Inner_141c70920
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

struct Object_141c70920
{
    void FUN_141c70920(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70920* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70920::FUN_141c70920(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70920

// @f4 0x141c70930
namespace f4m_141c70930 {
// FUN_141c70930: sets the float at +0x40 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
};

struct Object_141c70930 {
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
    Inner_141c70930* inner;  // 58

    void FUN_141c70930(float a_value);
};

void Object_141c70930::FUN_141c70930(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70930

// @f4 0x141c70940
namespace f4m_141c70940 {
void FUN_141c70770();

void FUN_141c70940(void)
{
    FUN_141c70770();
    return;
}
}   // namespace f4m_141c70940

// @f4 0x141c70950
namespace f4m_141c70950 {
void FUN_141c64950();

void FUN_141c70950(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c70950

// @f4 0x141c70960
namespace f4m_141c70960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c70960(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c70960

// @f4 0x141c709c0
namespace f4m_141c709c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c0b8;

class NiPSysEmitterDeclinationVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterDeclinationVarCtlr::GetRTTI() const
{
    return &DAT_145c0c0b8;
}
}   // namespace f4m_141c709c0

// @f4 0x141c709d0
namespace f4m_141c709d0 {
struct Self141c709d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
void FUN_141c709d0(Self141c709d0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c709d0

// @f4 0x141c709e0
namespace f4m_141c709e0 {
// NiPSysEmitterInitialRadiusCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29aa8;  // NiPSysEmitterInitialRadiusCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c709e0
{
	explicit ContextSave_FUN_141c709e0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterInitialRadiusCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c709e0(NiPSysEmitterInitialRadiusCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c709e0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterInitialRadiusCtlr), 0, false);
	NiPSysEmitterInitialRadiusCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterInitialRadiusCtlr*)memory;
		clone->vtbl = &DAT_142e29aa8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c709e0

// @f4 0x141c70ac0
namespace f4m_141c70ac0 {
void FUN_141c7fed0();

void FUN_141c70ac0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c70ac0

// @f4 0x141c70ad0
namespace f4m_141c70ad0 {
void FUN_141c7ff10();

void FUN_141c70ad0(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c70ad0

// @f4 0x141c70ae0
namespace f4m_141c70ae0 {
void FUN_141c7ffc0();

void FUN_141c70ae0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c70ae0

// @f4 0x141c70af0
namespace f4m_141c70af0 {
void FUN_141c7ffd0();

void FUN_141c70af0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c70af0

// @f4 0x141c70b00
namespace f4m_141c70b00 {
void FUN_141c7ffe0();

void FUN_141c70b00(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c70b00

// @f4 0x141c70bc0
namespace f4m_141c70bc0 {
struct DispatchObject141c70bc0 { const void* dispatch; };
extern const char DAT_142e29aa8[];
void FUN_141c801f0(DispatchObject141c70bc0* self);

DispatchObject141c70bc0* FUN_141c70bc0(DispatchObject141c70bc0* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e29aa8;
    return self;
}
}   // namespace f4m_141c70bc0

// @f4 0x141c70bf0
namespace f4m_141c70bf0 {
struct DispatchObject141c70bf0 { const void* dispatch; };
extern const char DAT_142e29aa8[];
void FUN_141c80240(DispatchObject141c70bf0* self);

DispatchObject141c70bf0* FUN_141c70bf0(DispatchObject141c70bf0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e29aa8;
    return self;
}
}   // namespace f4m_141c70bf0

// @f4 0x141c70c20
namespace f4m_141c70c20 {
extern "C" extern const void* DAT_145c0be60[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool FUN_141c64c50(Host* self, Arg2* arg2);

bool FUN_141c70c20(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0be60) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c70c20

// @f4 0x141c70cc0
namespace f4m_141c70cc0 {
struct Inner_141c70cc0
{
    uint8_t unk00[0x5C];
    uint32_t value; // 0x5C
};

struct Object_141c70cc0
{
    void FUN_141c70cc0(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70cc0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70cc0::FUN_141c70cc0(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70cc0

// @f4 0x141c70cd0
namespace f4m_141c70cd0 {
// FUN_141c70cd0: sets the float at +0x5C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70cd0 {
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
    uint32_t unk58;  // 58
    float    value;  // 5C
};

struct Object_141c70cd0 {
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
    Inner_141c70cd0* inner;  // 58

    void FUN_141c70cd0(float a_value);
};

void Object_141c70cd0::FUN_141c70cd0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70cd0

// @f4 0x141c70ce0
namespace f4m_141c70ce0 {
void FUN_141c70b10();

void FUN_141c70ce0(void)
{
    FUN_141c70b10();
    return;
}
}   // namespace f4m_141c70ce0

// @f4 0x141c70cf0
namespace f4m_141c70cf0 {
void FUN_141c64950();

void FUN_141c70cf0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c70cf0

// @f4 0x141c70d00
namespace f4m_141c70d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c70d00(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c70d00

// @f4 0x141c70d70
namespace f4m_141c70d70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c0d0;

class NiPSysEmitterInitialRadiusCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterInitialRadiusCtlr::GetRTTI() const
{
    return &DAT_145c0c0d0;
}
}   // namespace f4m_141c70d70

// @f4 0x141c70d80
namespace f4m_141c70d80 {
// movss dword ptr [rcx + 0x5c], xmm1. // src: reasoned name

void FUN_141c70d80(void* self, float a1)
{
    *(float*)((char*)self + 0x5c) = a1;
}
}   // namespace f4m_141c70d80

// @f4 0x141c70d90
namespace f4m_141c70d90 {
// NiPSysEmitterLifeSpanCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29ce8;  // NiPSysEmitterLifeSpanCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70d90
{
	explicit ContextSave_FUN_141c70d90(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterLifeSpanCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c70d90(NiPSysEmitterLifeSpanCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70d90 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterLifeSpanCtlr), 0, false);
	NiPSysEmitterLifeSpanCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterLifeSpanCtlr*)memory;
		clone->vtbl = &DAT_142e29ce8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70d90

// @f4 0x141c70e70
namespace f4m_141c70e70 {
void FUN_141c7fed0();

void FUN_141c70e70(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c70e70

// @f4 0x141c70e80
namespace f4m_141c70e80 {
void FUN_141c7ff10();

void FUN_141c70e80(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c70e80

// @f4 0x141c70e90
namespace f4m_141c70e90 {
void FUN_141c7ffc0();

void FUN_141c70e90(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c70e90

// @f4 0x141c70ea0
namespace f4m_141c70ea0 {
void FUN_141c7ffd0();

void FUN_141c70ea0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c70ea0

// @f4 0x141c70eb0
namespace f4m_141c70eb0 {
void FUN_141c7ffe0();

void FUN_141c70eb0(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c70eb0

// @f4 0x141c70f70
namespace f4m_141c70f70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29ce8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c70f70();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c70f70()
{
    FUN_141c801f0(this);
    vftable = DAT_142e29ce8;
    return this;
}
}   // namespace f4m_141c70f70

// @f4 0x141c70fa0
namespace f4m_141c70fa0 {
struct DispatchObject141c70fa0 { const void* dispatch; };
extern const char DAT_142e29ce8[];
void FUN_141c80240(DispatchObject141c70fa0* self);

DispatchObject141c70fa0* FUN_141c70fa0(DispatchObject141c70fa0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e29ce8;
    return self;
}
}   // namespace f4m_141c70fa0

// @f4 0x141c70fd0
namespace f4m_141c70fd0 {
extern "C" extern const void* DAT_145c0be60[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool FUN_141c64c50(Host* self, Arg2* arg2);

bool FUN_141c70fd0(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0be60) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c70fd0
