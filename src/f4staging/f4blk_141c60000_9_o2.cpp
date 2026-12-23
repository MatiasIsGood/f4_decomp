// src/f4staging/f4blk_141c60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141c699a0
namespace f4m_141c699a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c68610();

void FUN_141c699a0(void)
{
    FUN_141c68610();
    return;
}
}   // namespace f4m_141c699a0

// @f4 0x141c699d0
namespace f4m_141c699d0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141c65250(void* obj);
void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, bool deallocate);

// NiPSysAirFieldModifier::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_141c699d0(void* obj, int flags)
{
    FUN_141c65250(obj);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_141c699d0

// @f4 0x141c69a30
namespace f4m_141c69a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bfa0;

class NiPSysAirFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldModifier::GetRTTI() const
{
    return &DAT_145c0bfa0;
}
}   // namespace f4m_141c69a30

// @f4 0x141c69b00
namespace f4m_141c69b00 {
// NiPSysAirFieldSpreadCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e285d8;  // NiPSysAirFieldSpreadCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c69b00
{
	explicit ContextSave_FUN_141c69b00(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysAirFieldSpreadCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c69b00(NiPSysAirFieldSpreadCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c69b00 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysAirFieldSpreadCtlr), 0, false);
	NiPSysAirFieldSpreadCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysAirFieldSpreadCtlr*)memory;
		clone->vtbl = &DAT_142e285d8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c69b00

// @f4 0x141c69be0
namespace f4m_141c69be0 {
void FUN_141c7fed0();

void FUN_141c69be0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c69be0

// @f4 0x141c69bf0
namespace f4m_141c69bf0 {
void FUN_141c7ff10();

void FUN_141c69bf0(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c69bf0

// @f4 0x141c69c00
namespace f4m_141c69c00 {
void FUN_141c7ffc0();

void FUN_141c69c00(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c69c00

// @f4 0x141c69c10
namespace f4m_141c69c10 {
void FUN_141c7ffd0();

void FUN_141c69c10(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c69c10

// @f4 0x141c69c20
namespace f4m_141c69c20 {
void FUN_141c7ffe0();

void FUN_141c69c20(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c69c20

// @f4 0x141c69ce0
namespace f4m_141c69ce0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e285d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c69ce0();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c69ce0()
{
    FUN_141c801f0(this);
    vftable = DAT_142e285d8;
    return this;
}
}   // namespace f4m_141c69ce0

// @f4 0x141c69d10
namespace f4m_141c69d10 {
extern const void* DAT_142e285d8;

struct AirFieldSpreadController
{
    const void* vtable;

    AirFieldSpreadController* FUN_141c69d10();
};

void FUN_141c80240(AirFieldSpreadController* controller);

AirFieldSpreadController* AirFieldSpreadController::FUN_141c69d10()
{
    FUN_141c80240(this);
    vtable = &DAT_142e285d8;
    return this;
}
}   // namespace f4m_141c69d10

// @f4 0x141c69d40
namespace f4m_141c69d40 {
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

extern PSysCtlrRTTI DAT_145c0bfa0;  // NiPSysAirFieldModifier::ms_RTTI

// src: RTTI (.?AVNiPSysAirFieldSpreadCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldSpreadCtlrView {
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

bool FUN_141c64c50(NiPSysAirFieldSpreadCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldSpreadCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldSpreadCtlrView* controller, PSysCtlrSystem* target)
{
    if (!FUN_141c64c50(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&DAT_145c0bfa0, modifier);
}
}   // namespace f4m_141c69d40

// @f4 0x141c69de0
namespace f4m_141c69de0 {
// The spread of the controlled air field.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysFieldModifier); the field as the NIF format names it (src: nif.xml (NifTools), Max Distance), with
// its square after it (our own words).
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    unsigned char unknown030[0x14];
    float maxDistance;          // 044
    float maxDistanceSquared;   // 048
};

// src: RTTI (NiPSysAirFieldModifier); the fields as the NIF format names them (src: nif.xml (NifTools), Air Friction,
// Inherit Velocity, Spread).
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    unsigned char unknown050[0x28];
    float airFriction;       // 078
    float inheritVelocity;   // 07C
    unsigned char unknown080[0x4];
    float spread;            // 084
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysAirFieldSpreadCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldSpreadCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c69de0(float& value) const;
};

void NiPSysAirFieldSpreadCtlr::FUN_141c69de0(float& value) const
{
    value = static_cast<NiPSysAirFieldModifier*>(modifier)->spread;
}
}   // namespace f4m_141c69de0

// @f4 0x141c69e40
namespace f4m_141c69e40 {
void FUN_141c69c30();

void FUN_141c69e40(void)
{
    FUN_141c69c30();
    return;
}
}   // namespace f4m_141c69e40

// @f4 0x141c69e50
namespace f4m_141c69e50 {
void FUN_141c64950();

void FUN_141c69e50(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c69e50

// @f4 0x141c69e60
namespace f4m_141c69e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c69e60(void* apArg1, int apArg2)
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
}   // namespace f4m_141c69e60

// @f4 0x141c69ec0
namespace f4m_141c69ec0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bfb8;

class NiPSysAirFieldSpreadCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldSpreadCtlr::GetRTTI() const
{
    return &DAT_145c0bfb8;
}
}   // namespace f4m_141c69ec0

// @f4 0x141c69ed0
namespace f4m_141c69ed0 {
// FUN_141c69ed0: returns the float at +0x84.
// src: reasoned (name unknown)
struct Object_141c69ed0 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84

    float FUN_141c69ed0();
};

float Object_141c69ed0::FUN_141c69ed0()
{
    return value;
}
}   // namespace f4m_141c69ed0

// @f4 0x141c69ee0
namespace f4m_141c69ee0 {
// NiPSysAgeDeathModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the spawn-on-death flag.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct NiObject;
struct NiCloningProcess;

struct NiPSysAgeDeathModifier
{
	void* vtbl;
	char pad08[0x28];
	bool spawnOnDeath;      // +0x30
	char pad31[7];
	void* spawnModifier;    // +0x38
};

extern void* DAT_142e28818;  // NiPSysAgeDeathModifier vtable

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c65180(void* memory);
void FUN_141c64e00(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c69ee0
{
	explicit ContextSave_FUN_141c69ee0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c69ee0(NiPSysAgeDeathModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c69ee0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysAgeDeathModifier), 0, false);
	NiPSysAgeDeathModifier* clone;
	if (memory) {
		FUN_141c65180(memory);
		clone = (NiPSysAgeDeathModifier*)memory;
		clone->spawnOnDeath = false;
		clone->vtbl = &DAT_142e28818;
		clone->spawnModifier = 0;
	} else
		clone = 0;
	FUN_141c64e00(self, clone, cloning);
	clone->spawnOnDeath = self->spawnOnDeath;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c69ee0

// @f4 0x141c69fc0
namespace f4m_141c69fc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	char pad00[0x30];
	unsigned char u30;
};

void FUN_141c64e00();

void FUN_141c69fc0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	unsigned char v0 = apThis->u30;
	apArg1->u30 = (unsigned char)v0;
}
}   // namespace f4m_141c69fc0

// @f4 0x141c69ff0
namespace f4m_141c69ff0 {
// NiPSysAgeDeathModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the spawn-on-death flag and the spawn modifier link.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysAgeDeathModifier
{
	char pad00[0x18];
	uint32_t order;           // +0x18
	char pad1C[0x30 - 0x1C];
	bool spawnOnDeath;        // +0x30
};

void FUN_141c64e40(NiPSysAgeDeathModifier* self, NiStream* stream);

void FUN_141c69ff0(NiPSysAgeDeathModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	char value;
	StreamRead(stream, &value, 1);
	self->spawnOnDeath = value != 0;
	FUN_141bb9fe0(stream);
	self->order = 0;
}
}   // namespace f4m_141c69ff0
