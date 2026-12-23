// src/f4staging/f4blk_141c70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141c720d0
namespace f4m_141c720d0 {
void FUN_141c7fed0();

void FUN_141c720d0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c720d0

// @f4 0x141c720e0
namespace f4m_141c720e0 {
void FUN_141c7ff10();

void FUN_141c720e0(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c720e0

// @f4 0x141c720f0
namespace f4m_141c720f0 {
void FUN_141c7ffc0();

void FUN_141c720f0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c720f0

// @f4 0x141c72100
namespace f4m_141c72100 {
void FUN_141c7ffd0();

void FUN_141c72100(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c72100

// @f4 0x141c72110
namespace f4m_141c72110 {
void FUN_141c7ffe0();

void FUN_141c72110(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c72110

// @f4 0x141c721d0
namespace f4m_141c721d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2a828[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c721d0();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c721d0()
{
    FUN_141c801f0(this);
    vftable = DAT_142e2a828;
    return this;
}
}   // namespace f4m_141c721d0

// @f4 0x141c72200
namespace f4m_141c72200 {
struct DispatchObject141c72200 { const void* dispatch; };
extern const char DAT_142e2a828[];
void FUN_141c80240(DispatchObject141c72200* self);

DispatchObject141c72200* FUN_141c72200(DispatchObject141c72200* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2a828;
    return self;
}
}   // namespace f4m_141c72200

// @f4 0x141c72230
namespace f4m_141c72230 {
extern "C" extern const void* DAT_145c0c3b8[];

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

bool FUN_141c72230(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c3b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c72230

// @f4 0x141c722d0
namespace f4m_141c722d0 {
struct Inner_141c722d0
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object_141c722d0
{
    void FUN_141c722d0(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c722d0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c722d0::FUN_141c722d0(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c722d0

// @f4 0x141c722e0
namespace f4m_141c722e0 {
// FUN_141c722e0: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c722e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct Object_141c722e0 {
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
    Inner_141c722e0* inner;  // 58

    void FUN_141c722e0(float a_value);
};

void Object_141c722e0::FUN_141c722e0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c722e0

// @f4 0x141c722f0
namespace f4m_141c722f0 {
void FUN_141c72120();

void FUN_141c722f0(void)
{
    FUN_141c72120();
    return;
}
}   // namespace f4m_141c722f0

// @f4 0x141c72300
namespace f4m_141c72300 {
void FUN_141c64950();

void FUN_141c72300(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c72300

// @f4 0x141c72310
namespace f4m_141c72310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c72310(void* apArg1, int apArg2)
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
}   // namespace f4m_141c72310

// @f4 0x141c72380
namespace f4m_141c72380 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c160;

class NiPSysFieldMagnitudeCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMagnitudeCtlr::GetRTTI() const
{
    return &DAT_145c0c160;
}
}   // namespace f4m_141c72380

// @f4 0x141c72390
namespace f4m_141c72390 {
struct ObjectWithFloat38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  float value38;
};

void FUN_141c72390(ObjectWithFloat38 *object, float value) {
  object->value38 = value;
}
}   // namespace f4m_141c72390

// @f4 0x141c723a0
namespace f4m_141c723a0 {
// NiPSysFieldMaxDistanceCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2aa68;  // NiPSysFieldMaxDistanceCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c723a0
{
	explicit ContextSave_FUN_141c723a0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysFieldMaxDistanceCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c723a0(NiPSysFieldMaxDistanceCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c723a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysFieldMaxDistanceCtlr), 0, false);
	NiPSysFieldMaxDistanceCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysFieldMaxDistanceCtlr*)memory;
		clone->vtbl = &DAT_142e2aa68;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c723a0

// @f4 0x141c72480
namespace f4m_141c72480 {
void FUN_141c7fed0();

void FUN_141c72480(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c72480

// @f4 0x141c72490
namespace f4m_141c72490 {
void FUN_141c7ff10();

void FUN_141c72490(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c72490

// @f4 0x141c724a0
namespace f4m_141c724a0 {
void FUN_141c7ffc0();

void FUN_141c724a0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c724a0

// @f4 0x141c724b0
namespace f4m_141c724b0 {
void FUN_141c7ffd0();

void FUN_141c724b0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c724b0

// @f4 0x141c724c0
namespace f4m_141c724c0 {
void FUN_141c7ffe0();

void FUN_141c724c0(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c724c0

// @f4 0x141c72580
namespace f4m_141c72580 {
struct DispatchObject141c72580 { const void* dispatch; };
extern const char DAT_142e2aa68[];
void FUN_141c801f0(DispatchObject141c72580* self);

DispatchObject141c72580* FUN_141c72580(DispatchObject141c72580* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2aa68;
    return self;
}
}   // namespace f4m_141c72580

// @f4 0x141c725b0
namespace f4m_141c725b0 {
struct DispatchObject141c725b0 { const void* dispatch; };
extern const char DAT_142e2aa68[];
void FUN_141c80240(DispatchObject141c725b0* self);

DispatchObject141c725b0* FUN_141c725b0(DispatchObject141c725b0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2aa68;
    return self;
}
}   // namespace f4m_141c725b0

// @f4 0x141c725e0
namespace f4m_141c725e0 {
extern "C" extern const void* DAT_145c0c3b8[];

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

bool FUN_141c725e0(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c3b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c725e0

// @f4 0x141c72680
namespace f4m_141c72680 {
struct Inner_141c72680
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object_141c72680
{
    void FUN_141c72680(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c72680* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c72680::FUN_141c72680(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c72680

// @f4 0x141c72690
namespace f4m_141c72690 {
// Sets the controlled field's maximum distance, and its square.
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

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysFieldMaxDistanceCtlr; base NiPSysModifierFloatCtlr)
class NiPSysFieldMaxDistanceCtlr : public NiPSysModifierCtlr
{
public:
    void FUN_141c72690(float value);
};

void NiPSysFieldMaxDistanceCtlr::FUN_141c72690(float value)
{
    NiPSysFieldModifier* field = static_cast<NiPSysFieldModifier*>(modifier);
    field->maxDistance = value;
    field->maxDistanceSquared = value * value;
}
}   // namespace f4m_141c72690

// @f4 0x141c726b0
namespace f4m_141c726b0 {
void FUN_141c724d0();

void FUN_141c726b0(void)
{
    FUN_141c724d0();
    return;
}
}   // namespace f4m_141c726b0

// @f4 0x141c726c0
namespace f4m_141c726c0 {
void FUN_141c64950();

void FUN_141c726c0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c726c0

// @f4 0x141c726d0
namespace f4m_141c726d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c726d0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c726d0

// @f4 0x141c72740
namespace f4m_141c72740 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c178;

class NiPSysFieldMaxDistanceCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMaxDistanceCtlr::GetRTTI() const
{
    return &DAT_145c0c178;
}
}   // namespace f4m_141c72740

// @f4 0x141c72750
namespace f4m_141c72750 {
// Stand-in for the object whose tracked value and its square are cached.
// src: reasoned from the accessed field offsets (0x44 / 0x48).
struct ValueCache {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;   // +0x40
    float value;      // +0x44: last assigned value
    float squared;    // +0x48: square of the last value
};

// Stores the value and caches its square.  src: FUN_141c72750 (address).
void FUN_141c72750(ValueCache* self, float value)
{
    self->value = value;
    self->squared = value * value;
}
}   // namespace f4m_141c72750

// @f4 0x141c72760
namespace f4m_141c72760 {
// NiPSysGravityFieldModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base field-modifier
// members, then sets the clone's gravity axis from the original's.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Point3_FUN_141c72760
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysGravityFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	Point3_FUN_141c72760 gravityAxis;  // +0x50
	char pad5C[0xC];
};

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityFieldModifier* FUN_141c72f70(void* memory);
void FUN_141c802f0(void* self, void* clone, void* cloning);
void FUN_141c73470(NiPSysGravityFieldModifier* self, const Point3_FUN_141c72760* gravityAxis);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c72760
{
	explicit ContextSave_FUN_141c72760(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c72760(NiPSysGravityFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c72760 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysGravityFieldModifier), 0, false);
	NiPSysGravityFieldModifier* clone;
	if (memory)
		clone = FUN_141c72f70(memory);
	else
		clone = 0;
	FUN_141c802f0(self, clone, cloning);
	FUN_141c73470(clone, &self->gravityAxis);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c72760

// @f4 0x141c72830
namespace f4m_141c72830 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void FUN_141c802f0();
void FUN_141c73470(unsigned __int64, void*);

void FUN_141c72830(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c802f0();
	FUN_141c73470(auiArg1, &apThis->k50);
}
}   // namespace f4m_141c72830

// @f4 0x141c72870
namespace f4m_141c72870 {
// NiPSysGravityFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data and the direction, then sets the direction.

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
struct NiPSysGravityFieldModifier
{
	char pad00[0x50];
	NiPoint3 direction;  // +0x50
};

void FUN_141c80340(NiPSysGravityFieldModifier* self, NiStream* stream);
void FUN_141c73470(NiPSysGravityFieldModifier* self, const NiPoint3* direction);

void FUN_141c72870(NiPSysGravityFieldModifier* self, NiStream* stream)
{
	FUN_141c80340(self, stream);
	FUN_141b8f960(&self->direction, stream);
	FUN_141c73470(self, &self->direction);
}
}   // namespace f4m_141c72870

// @f4 0x141c728c0
namespace f4m_141c728c0 {
void FUN_141c80410();

void FUN_141c728c0(void)
{
    FUN_141c80410();
    return;
}
}   // namespace f4m_141c728c0

// @f4 0x141c728d0
namespace f4m_141c728d0 {
void FUN_141c80450();

void FUN_141c728d0(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c728d0

// @f4 0x141c728e0
namespace f4m_141c728e0 {
// Writes a gravity field modifier: its base class's data, then its direction.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void FUN_141b8f9f0(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiPSysFieldModifier)
class NiPSysFieldModifier
{
public:
    void FUN_141c80460(NiStream& stream);   // NiPSysFieldModifier::SaveBinary, the base class's own

    unsigned char unknown000[0x50];
};

// src: RTTI (NiPSysGravityFieldModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityFieldModifier : public NiPSysFieldModifier
{
public:
    void FUN_141c728e0(NiStream& stream);

    NiPoint3 direction;
};

void NiPSysGravityFieldModifier::FUN_141c728e0(NiStream& stream)
{
    NiPSysFieldModifier::FUN_141c80460(stream);
    direction.FUN_141b8f9f0(stream);
}
}   // namespace f4m_141c728e0

// @f4 0x141c72a10
namespace f4m_141c72a10 {
// The virtual table of NiPSysGravityFieldModifier, written into the object before the derived members.
// src: RTTI
extern "C" uint8_t DAT_142e2aca8[];

extern "C" void FUN_141c805c0(void* self, void* arg2, void* arg3, void* arg4, float value5, uint8_t flag6, float value7);
extern "C" void FUN_141c73470(void* self, void* vector);

// Initializes the field modifier: base state, virtual table, then the gravity direction.  src: RTTI (class key)
void* NiPSysGravityFieldModifier_Init(void* self, void* arg2, void* arg3, void* arg4, float value5, uint8_t flag6,
                                      float value7, void* vector)
{
    FUN_141c805c0(self, arg2, arg3, arg4, value5, flag6, value7);
    *(void**)self = DAT_142e2aca8;
    FUN_141c73470(self, vector);
    return self;
}
}   // namespace f4m_141c72a10

// @f4 0x141c72e60
namespace f4m_141c72e60 {
// NiPSysGravityFieldModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysGravityFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c72e60(NiPSysGravityFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityFieldModifier* dest = (NiPSysGravityFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c72e60
