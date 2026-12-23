// src/f4staging/f4blk_141c70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c71070
namespace f4m_141c71070 {
struct Inner_141c71070
{
    uint8_t unk00[0x64];
    uint32_t value; // 0x64
};

struct Object_141c71070
{
    void FUN_141c71070(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71070* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71070::FUN_141c71070(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71070

// @f4 0x141c71080
namespace f4m_141c71080 {
// FUN_141c71080: sets the float at +0x64 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71080 {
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
    uint32_t unk60;  // 60
    float    value;  // 64
};

struct Object_141c71080 {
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
    Inner_141c71080* inner;  // 58

    void FUN_141c71080(float a_value);
};

void Object_141c71080::FUN_141c71080(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71080

// @f4 0x141c71090
namespace f4m_141c71090 {
void FUN_141c70ec0();

void FUN_141c71090(void)
{
    FUN_141c70ec0();
    return;
}
}   // namespace f4m_141c71090

// @f4 0x141c710a0
namespace f4m_141c710a0 {
void FUN_141c64950();

void FUN_141c710a0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c710a0

// @f4 0x141c710b0
namespace f4m_141c710b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c710b0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c710b0

// @f4 0x141c71110
namespace f4m_141c71110 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c0e8;

class NiPSysEmitterLifeSpanCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterLifeSpanCtlr::GetRTTI() const
{
    return &DAT_145c0c0e8;
}
}   // namespace f4m_141c71110

// @f4 0x141c71120
namespace f4m_141c71120 {
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void FUN_141c71120(void* self, float a1)
{
    *(float*)((char*)self + 0x64) = a1;
}
}   // namespace f4m_141c71120

// @f4 0x141c71130
namespace f4m_141c71130 {
// NiPSysEmitterPlanarAngleCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29f28;  // NiPSysEmitterPlanarAngleCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71130
{
	explicit ContextSave_FUN_141c71130(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c71130(NiPSysEmitterPlanarAngleCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71130 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterPlanarAngleCtlr), 0, false);
	NiPSysEmitterPlanarAngleCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterPlanarAngleCtlr*)memory;
		clone->vtbl = &DAT_142e29f28;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71130

// @f4 0x141c71210
namespace f4m_141c71210 {
void FUN_141c7fed0();

void FUN_141c71210(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c71210

// @f4 0x141c71220
namespace f4m_141c71220 {
void FUN_141c7ff10();

void FUN_141c71220(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c71220

// @f4 0x141c71230
namespace f4m_141c71230 {
void FUN_141c7ffc0();

void FUN_141c71230(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c71230

// @f4 0x141c71240
namespace f4m_141c71240 {
void FUN_141c7ffd0();

void FUN_141c71240(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c71240

// @f4 0x141c71250
namespace f4m_141c71250 {
void FUN_141c7ffe0();

void FUN_141c71250(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c71250

// @f4 0x141c71310
namespace f4m_141c71310 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29f28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c71310();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c71310()
{
    FUN_141c801f0(this);
    vftable = DAT_142e29f28;
    return this;
}
}   // namespace f4m_141c71310

// @f4 0x141c71340
namespace f4m_141c71340 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29f28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c71340();
};
// Base class constructor.
void FUN_141c80240(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c71340()
{
    FUN_141c80240(this);
    vftable = DAT_142e29f28;
    return this;
}
}   // namespace f4m_141c71340

// @f4 0x141c71370
namespace f4m_141c71370 {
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

bool FUN_141c71370(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71370

// @f4 0x141c71410
namespace f4m_141c71410 {
struct Inner_141c71410
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object_141c71410
{
    void FUN_141c71410(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71410* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71410::FUN_141c71410(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71410

// @f4 0x141c71420
namespace f4m_141c71420 {
// FUN_141c71420: sets the float at +0x44 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71420 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t unk40;  // 40
    float    value;  // 44
};

struct Object_141c71420 {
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
    Inner_141c71420* inner;  // 58

    void FUN_141c71420(float a_value);
};

void Object_141c71420::FUN_141c71420(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71420

// @f4 0x141c71430
namespace f4m_141c71430 {
void FUN_141c71260();

void FUN_141c71430(void)
{
    FUN_141c71260();
    return;
}
}   // namespace f4m_141c71430

// @f4 0x141c71440
namespace f4m_141c71440 {
void FUN_141c64950();

void FUN_141c71440(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c71440

// @f4 0x141c71450
namespace f4m_141c71450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c71450(void* apArg1, int apArg2)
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
}   // namespace f4m_141c71450

// @f4 0x141c714c0
namespace f4m_141c714c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c100;

class NiPSysEmitterPlanarAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterPlanarAngleCtlr::GetRTTI() const
{
    return &DAT_145c0c100;
}
}   // namespace f4m_141c714c0

// @f4 0x141c714d0
namespace f4m_141c714d0 {
// movss dword ptr [rcx + 0x44], xmm1. // src: reasoned name

void FUN_141c714d0(void* self, float a1)
{
    *(float*)((char*)self + 0x44) = a1;
}
}   // namespace f4m_141c714d0

// @f4 0x141c714e0
namespace f4m_141c714e0 {
// NiPSysEmitterPlanarAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a168;  // NiPSysEmitterPlanarAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c714e0
{
	explicit ContextSave_FUN_141c714e0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c714e0(NiPSysEmitterPlanarAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c714e0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterPlanarAngleVarCtlr), 0, false);
	NiPSysEmitterPlanarAngleVarCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterPlanarAngleVarCtlr*)memory;
		clone->vtbl = &DAT_142e2a168;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c714e0

// @f4 0x141c715c0
namespace f4m_141c715c0 {
void FUN_141c7fed0();

void FUN_141c715c0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c715c0

// @f4 0x141c715d0
namespace f4m_141c715d0 {
void FUN_141c7ff10();

void FUN_141c715d0(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c715d0

// @f4 0x141c715e0
namespace f4m_141c715e0 {
void FUN_141c7ffc0();

void FUN_141c715e0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c715e0

// @f4 0x141c715f0
namespace f4m_141c715f0 {
void FUN_141c7ffd0();

void FUN_141c715f0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c715f0

// @f4 0x141c71600
namespace f4m_141c71600 {
void FUN_141c7ffe0();

void FUN_141c71600(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c71600

// @f4 0x141c716c0
namespace f4m_141c716c0 {
struct DispatchObject141c716c0 { const void* dispatch; };
extern const char DAT_142e2a168[];
void FUN_141c801f0(DispatchObject141c716c0* self);

DispatchObject141c716c0* FUN_141c716c0(DispatchObject141c716c0* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2a168;
    return self;
}
}   // namespace f4m_141c716c0

// @f4 0x141c716f0
namespace f4m_141c716f0 {
struct DispatchObject141c716f0 { const void* dispatch; };
extern const char DAT_142e2a168[];
void FUN_141c80240(DispatchObject141c716f0* self);

DispatchObject141c716f0* FUN_141c716f0(DispatchObject141c716f0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2a168;
    return self;
}
}   // namespace f4m_141c716f0

// @f4 0x141c71720
namespace f4m_141c71720 {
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

bool FUN_141c71720(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71720

// @f4 0x141c717c0
namespace f4m_141c717c0 {
struct Inner_141c717c0
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object_141c717c0
{
    void FUN_141c717c0(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c717c0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c717c0::FUN_141c717c0(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c717c0

// @f4 0x141c717d0
namespace f4m_141c717d0 {
// FUN_141c717d0: sets the float at +0x48 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c717d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    float    value;  // 48
};

struct Object_141c717d0 {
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
    Inner_141c717d0* inner;  // 58

    void FUN_141c717d0(float a_value);
};

void Object_141c717d0::FUN_141c717d0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c717d0

// @f4 0x141c717e0
namespace f4m_141c717e0 {
// src: PC_PDB_2019 0x141c717e0
class NiPSysModifierFloatCtlr;
extern void FUN_141c71610(NiPSysModifierFloatCtlr* controller);

class __declspec(novtable) NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysModifierFloatCtlr() { FUN_141c71610(this); }
};

class __declspec(novtable) NiPSysEmitterPlanarAngleVarCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysEmitterPlanarAngleVarCtlr();
};

// src: PC_PDB_2019 0x141c717e0
NiPSysEmitterPlanarAngleVarCtlr::~NiPSysEmitterPlanarAngleVarCtlr()
{
}
}   // namespace f4m_141c717e0

// @f4 0x141c717f0
namespace f4m_141c717f0 {
void FUN_141c64950();

void FUN_141c717f0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c717f0

// @f4 0x141c71800
namespace f4m_141c71800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c71800(void* apArg1, int apArg2)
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
}   // namespace f4m_141c71800

// @f4 0x141c71870
namespace f4m_141c71870 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c118;

class NiPSysEmitterPlanarAngleVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterPlanarAngleVarCtlr::GetRTTI() const
{
    return &DAT_145c0c118;
}
}   // namespace f4m_141c71870

// @f4 0x141c71880
namespace f4m_141c71880 {
// movss dword ptr [rcx + 0x48], xmm1. // src: reasoned name

void FUN_141c71880(void* self, float a1)
{
    *(float*)((char*)self + 0x48) = a1;
}
}   // namespace f4m_141c71880

// @f4 0x141c71890
namespace f4m_141c71890 {
// NiPSysEmitterSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a3a8;  // NiPSysEmitterSpeedCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71890
{
	explicit ContextSave_FUN_141c71890(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysEmitterSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c71890(NiPSysEmitterSpeedCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71890 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysEmitterSpeedCtlr), 0, false);
	NiPSysEmitterSpeedCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysEmitterSpeedCtlr*)memory;
		clone->vtbl = &DAT_142e2a3a8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71890

// @f4 0x141c71970
namespace f4m_141c71970 {
void FUN_141c7fed0();

void FUN_141c71970(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c71970

// @f4 0x141c71980
namespace f4m_141c71980 {
void FUN_141c7ff10();

void FUN_141c71980(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c71980

// @f4 0x141c71990
namespace f4m_141c71990 {
void FUN_141c7ffc0();

void FUN_141c71990(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c71990

// @f4 0x141c719a0
namespace f4m_141c719a0 {
void FUN_141c7ffd0();

void FUN_141c719a0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c719a0

// @f4 0x141c719b0
namespace f4m_141c719b0 {
void FUN_141c7ffe0();

void FUN_141c719b0(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c719b0

// @f4 0x141c71a70
namespace f4m_141c71a70 {
struct DispatchObject141c71a70 { const void* dispatch; };
extern const char DAT_142e2a3a8[];
void FUN_141c801f0(DispatchObject141c71a70* self);

DispatchObject141c71a70* FUN_141c71a70(DispatchObject141c71a70* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2a3a8;
    return self;
}
}   // namespace f4m_141c71a70

// @f4 0x141c71aa0
namespace f4m_141c71aa0 {
struct DispatchObject141c71aa0 { const void* dispatch; };
extern const char DAT_142e2a3a8[];
void FUN_141c80240(DispatchObject141c71aa0* self);

DispatchObject141c71aa0* FUN_141c71aa0(DispatchObject141c71aa0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2a3a8;
    return self;
}
}   // namespace f4m_141c71aa0

// @f4 0x141c71ad0
namespace f4m_141c71ad0 {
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

bool FUN_141c71ad0(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71ad0

// @f4 0x141c71b70
namespace f4m_141c71b70 {
struct Inner_141c71b70
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct Object_141c71b70
{
    void FUN_141c71b70(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71b70* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71b70::FUN_141c71b70(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71b70

// @f4 0x141c71b80
namespace f4m_141c71b80 {
// FUN_141c71b80: sets the float at +0x34 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71b80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    float    value;  // 34
};

struct Object_141c71b80 {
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
    Inner_141c71b80* inner;  // 58

    void FUN_141c71b80(float a_value);
};

void Object_141c71b80::FUN_141c71b80(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71b80

// @f4 0x141c71b90
namespace f4m_141c71b90 {
void FUN_141c719c0();

void FUN_141c71b90(void)
{
    FUN_141c719c0();
    return;
}
}   // namespace f4m_141c71b90

// @f4 0x141c71ba0
namespace f4m_141c71ba0 {
void FUN_141c64950();

void FUN_141c71ba0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c71ba0

// @f4 0x141c71bb0
namespace f4m_141c71bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c71bb0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c71bb0

// @f4 0x141c71c10
namespace f4m_141c71c10 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c130;

class NiPSysEmitterSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterSpeedCtlr::GetRTTI() const
{
    return &DAT_145c0c130;
}
}   // namespace f4m_141c71c10

// @f4 0x141c71c20
namespace f4m_141c71c20 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    unsigned char pad30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    float unk34;
};

float FUN_141c71c20(C* self)
{
    return self->unk34;
}
}   // namespace f4m_141c71c20

// @f4 0x141c71c30
namespace f4m_141c71c30 {
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void FUN_141c71c30(void* self, float a1)
{
    *(float*)((char*)self + 0x34) = a1;
}
}   // namespace f4m_141c71c30

// @f4 0x141c71c40
namespace f4m_141c71c40 {
// NiPSysFieldAttenuationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a5e8;  // NiPSysFieldAttenuationCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71c40
{
	explicit ContextSave_FUN_141c71c40(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysFieldAttenuationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c71c40(NiPSysFieldAttenuationCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71c40 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysFieldAttenuationCtlr), 0, false);
	NiPSysFieldAttenuationCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysFieldAttenuationCtlr*)memory;
		clone->vtbl = &DAT_142e2a5e8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71c40

// @f4 0x141c71d20
namespace f4m_141c71d20 {
void FUN_141c7fed0();

void FUN_141c71d20(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c71d20

// @f4 0x141c71d30
namespace f4m_141c71d30 {
void FUN_141c7ff10();

void FUN_141c71d30(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c71d30

// @f4 0x141c71d40
namespace f4m_141c71d40 {
// src: PC_PDB_2019 0x141c71d40
class NiObject;

class NiPSysFieldAttenuationCtlr
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

extern bool FUN_141c7ffc0(NiPSysFieldAttenuationCtlr* controller, NiObject* pkObject);

// src: PC_PDB_2019 0x141c71d40
bool NiPSysFieldAttenuationCtlr::IsEqual(NiObject* pkObject)
{
    return FUN_141c7ffc0(this, pkObject);
}
}   // namespace f4m_141c71d40

// @f4 0x141c71d50
namespace f4m_141c71d50 {
void FUN_141c7ffd0();

void FUN_141c71d50(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c71d50

// @f4 0x141c71d60
namespace f4m_141c71d60 {
void FUN_141c7ffe0();

void FUN_141c71d60(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c71d60

// @f4 0x141c71e20
namespace f4m_141c71e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2a5e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c71e20();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c71e20()
{
    FUN_141c801f0(this);
    vftable = DAT_142e2a5e8;
    return this;
}
}   // namespace f4m_141c71e20

// @f4 0x141c71e50
namespace f4m_141c71e50 {
struct DispatchObject141c71e50 { const void* dispatch; };
extern const char DAT_142e2a5e8[];
void FUN_141c80240(DispatchObject141c71e50* self);

DispatchObject141c71e50* FUN_141c71e50(DispatchObject141c71e50* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2a5e8;
    return self;
}
}   // namespace f4m_141c71e50

// @f4 0x141c71e80
namespace f4m_141c71e80 {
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

bool FUN_141c71e80(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71e80

// @f4 0x141c71f20
namespace f4m_141c71f20 {
struct Inner_141c71f20
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c71f20
{
    void FUN_141c71f20(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71f20* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71f20::FUN_141c71f20(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71f20

// @f4 0x141c71f30
namespace f4m_141c71f30 {
// FUN_141c71f30: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71f30 {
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

struct Object_141c71f30 {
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
    Inner_141c71f30* inner;  // 58

    void FUN_141c71f30(float a_value);
};

void Object_141c71f30::FUN_141c71f30(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71f30

// @f4 0x141c71f40
namespace f4m_141c71f40 {
void FUN_141c71d70();

void FUN_141c71f40(void)
{
    FUN_141c71d70();
    return;
}
}   // namespace f4m_141c71f40

// @f4 0x141c71f50
namespace f4m_141c71f50 {
void FUN_141c64950();

void FUN_141c71f50(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c71f50

// @f4 0x141c71f60
namespace f4m_141c71f60 {
class NiPSysFieldAttenuationCtlr;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141c64950(NiPSysFieldAttenuationCtlr* controller);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NiPSysFieldAttenuationCtlr* FUN_141c71f60(NiPSysFieldAttenuationCtlr* controller, uint32_t flags)
{
    FUN_141c64950(controller);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_141c71f60

// @f4 0x141c71fd0
namespace f4m_141c71fd0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c148;

class NiPSysFieldAttenuationCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldAttenuationCtlr::GetRTTI() const
{
    return &DAT_145c0c148;
}
}   // namespace f4m_141c71fd0

// @f4 0x141c71fe0
namespace f4m_141c71fe0 {
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void FUN_141c71fe0(void* self, float a1)
{
    *(float*)((char*)self + 0x3c) = a1;
}
}   // namespace f4m_141c71fe0

// @f4 0x141c71ff0
namespace f4m_141c71ff0 {
// NiPSysFieldMagnitudeCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a828;  // NiPSysFieldMagnitudeCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71ff0
{
	explicit ContextSave_FUN_141c71ff0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysFieldMagnitudeCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c71ff0(NiPSysFieldMagnitudeCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71ff0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysFieldMagnitudeCtlr), 0, false);
	NiPSysFieldMagnitudeCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysFieldMagnitudeCtlr*)memory;
		clone->vtbl = &DAT_142e2a828;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71ff0
