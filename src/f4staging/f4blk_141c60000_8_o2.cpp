// src/f4staging/f4blk_141c60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x141c68020
namespace f4m_141c68020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e28208[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c68020();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c68020()
{
    FUN_141c801f0(this);
    vftable = DAT_142e28208;
    return this;
}
}   // namespace f4m_141c68020

// @f4 0x141c68050
namespace f4m_141c68050 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e28208[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c68050();
};
// Base class constructor.
void FUN_141c80240(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c68050()
{
    FUN_141c80240(this);
    vftable = DAT_142e28208;
    return this;
}
}   // namespace f4m_141c68050

// @f4 0x141c68080
namespace f4m_141c68080 {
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

// src: RTTI (.?AVNiPSysAirFieldInheritVelocityCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldInheritVelocityCtlrView {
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

bool FUN_141c64c50(NiPSysAirFieldInheritVelocityCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldInheritVelocityCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldInheritVelocityCtlrView* controller, PSysCtlrSystem* target)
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
}   // namespace f4m_141c68080

// @f4 0x141c68120
namespace f4m_141c68120 {
// The inherited velocity of the controlled air field.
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

// src: RTTI (NiPSysAirFieldInheritVelocityCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldInheritVelocityCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c68120(float& value) const;
};

void NiPSysAirFieldInheritVelocityCtlr::FUN_141c68120(float& value) const
{
    value = static_cast<NiPSysAirFieldModifier*>(modifier)->inheritVelocity;
}
}   // namespace f4m_141c68120

// @f4 0x141c68130
namespace f4m_141c68130 {
class NiPSysAirFieldModifier
{
public:
    unsigned char m_unused_0000[0x7c];      // +0x00
    float m_fInheritVelocity;               // +0x7c
};

class NiPSysAirFieldInheritVelocityCtlr
{
public:
    virtual void SetTargetFloatValue(float fValue);

    unsigned char m_unused_0008[0x50];      // +0x08
    NiPSysAirFieldModifier* m_pTarget;      // +0x58
};

// src: PC_PDB_2019 0x141c68130
void NiPSysAirFieldInheritVelocityCtlr::SetTargetFloatValue(float fValue)
{
    if (!(fValue >= 0.0f))
        fValue = 0.0f;
    if (fValue > 1.0f)
        fValue = 1.0f;
    m_pTarget->m_fInheritVelocity = fValue;
}
}   // namespace f4m_141c68130

// @f4 0x141c68160
namespace f4m_141c68160 {
void FUN_141c67f70();

void FUN_141c68160(void)
{
    FUN_141c67f70();
    return;
}
}   // namespace f4m_141c68160

// @f4 0x141c68170
namespace f4m_141c68170 {
void FUN_141c64950();

void FUN_141c68170(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c68170

// @f4 0x141c68180
namespace f4m_141c68180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c68180(void* apArg1, int apArg2)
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
}   // namespace f4m_141c68180

// @f4 0x141c681f0
namespace f4m_141c681f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf88;

class NiPSysAirFieldInheritVelocityCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldInheritVelocityCtlr::GetRTTI() const
{
    return &DAT_145c0bf88;
}
}   // namespace f4m_141c681f0

// @f4 0x141c68200
namespace f4m_141c68200 {
class Cls141c68200 {
public:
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
    uint32_t unk78;
    float m_f7c;

    void FUN_141c68200(float v);
};
void Cls141c68200::FUN_141c68200(float v)
{
    float t = v;
    if (!(v >= 0.0f)) { t = 0.0f; }
    else if (v > 1.0f) { t = 1.0f; }
    m_f7c = t;
}
}   // namespace f4m_141c68200

// @f4 0x141c68230
namespace f4m_141c68230 {
// NiPSysAirFieldModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base field-modifier
// members, then sets the clone's direction from the original's.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Point3_FUN_141c68230
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysAirFieldModifier
{
	void* vtbl;
	char pad08[0x58];
	Point3_FUN_141c68230 direction;  // +0x60
	char pad6C[0x1C];
};

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysAirFieldModifier* FUN_141c69090(void* memory);
void FUN_141c802f0(void* self, void* clone, void* cloning);
void FUN_141c69a40(NiPSysAirFieldModifier* self, const Point3_FUN_141c68230* direction);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c68230
{
	explicit ContextSave_FUN_141c68230(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c68230(NiPSysAirFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c68230 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysAirFieldModifier), 0, false);
	NiPSysAirFieldModifier* clone;
	if (memory)
		clone = FUN_141c69090(memory);
	else
		clone = 0;
	FUN_141c802f0(self, clone, cloning);
	FUN_141c69a40(clone, &self->direction);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c68230

// @f4 0x141c68300
namespace f4m_141c68300 {
struct Object;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x60];
	Member60_Object k60;
};

void FUN_141c802f0();
void FUN_141c69a40(unsigned __int64, void*);

void FUN_141c68300(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c802f0();
	FUN_141c69a40(auiArg1, &apThis->k60);
}
}   // namespace f4m_141c68300

// @f4 0x141c68340
namespace f4m_141c68340 {
// NiPSysAirFieldModifier::LoadBinary (vtable slot 27): loads the base field
// modifier data and the direction (then sets it), air friction, inherit
// velocity, three flags and the spread.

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
struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	NiPoint3 direction;          // +0x60
	char pad6C[0x78 - 0x6C];
	float airFriction;           // +0x78
	float inheritVelocity;       // +0x7C
	bool inheritRotation;        // +0x80
	bool componentOnly;          // +0x81
	bool enableSpread;           // +0x82
	char pad83;
	float spread;                // +0x84
};

void FUN_141c80340(NiPSysAirFieldModifier* self, NiStream* stream);
void FUN_141c69a40(NiPSysAirFieldModifier* self, const NiPoint3* direction);

void FUN_141c68340(NiPSysAirFieldModifier* self, NiStream* stream)
{
	FUN_141c80340(self, stream);
	FUN_141b8f960(&self->direction, stream);
	FUN_141c69a40(self, &self->direction);
	StreamRead(stream, &self->airFriction, 4);
	StreamRead(stream, &self->inheritVelocity, 4);
	char value;
	StreamRead(stream, &value, 1);
	self->inheritRotation = value != 0;
	StreamRead(stream, &value, 1);
	self->componentOnly = value != 0;
	StreamRead(stream, &value, 1);
	self->enableSpread = value != 0;
	StreamRead(stream, &self->spread, 4);
}
}   // namespace f4m_141c68340

// @f4 0x141c68470
namespace f4m_141c68470 {
void FUN_141c80410();

void FUN_141c68470(void)
{
    FUN_141c80410();
    return;
}
}   // namespace f4m_141c68470

// @f4 0x141c68480
namespace f4m_141c68480 {
void FUN_141c80450();

void FUN_141c68480(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c68480

// @f4 0x141c68490
namespace f4m_141c68490 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
void FUN_141c80460();
void FUN_141b8f9f0(uint64_t, uint64_t);

void FUN_141c68490(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  FUN_141c80460();

  FUN_141b8f9f0((uint64_t)(argument1 + 0x60),(uint64_t)(argument2));

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x78), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x7c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x80);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x81);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x82);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x84), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c68490

// @f4 0x141c68610
namespace f4m_141c68610 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141c69090(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141c68610 {
    uint32_t prev;

    AutoTag_141c68610(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_141c68610()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_141c68610()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x88-byte object under TLS tag 0x3e.
// src: reasoned name
void* AllocWithTag_141c68610()
{
    AutoTag_141c68610 guard(0x3e);
    void* obj = FUN_141b0efd0(GetMemMgr_141c68610(), 0x88, 0, false);
    if (obj) {
        return FUN_141c69090(obj);
    }
    return 0;
}
}   // namespace f4m_141c68610

// @f4 0x141c68f80
namespace f4m_141c68f80 {
// NiPSysAirFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysAirFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c68f80(NiPSysAirFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysAirFieldModifier* dest = (NiPSysAirFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c68f80
