// src/f4staging/f4blk_141c70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c74020
namespace f4m_141c74020 {
void FUN_141c7fed0();

void FUN_141c74020(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c74020

// @f4 0x141c74030
namespace f4m_141c74030 {
void FUN_141c7ff10();

void FUN_141c74030(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c74030

// @f4 0x141c74040
namespace f4m_141c74040 {
void FUN_141c7ffc0();

void FUN_141c74040(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c74040

// @f4 0x141c74050
namespace f4m_141c74050 {
void FUN_141c7ffd0();

void FUN_141c74050(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c74050

// @f4 0x141c74060
namespace f4m_141c74060 {
void FUN_141c7ffe0();

void FUN_141c74060(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c74060

// @f4 0x141c74120
namespace f4m_141c74120 {
struct DispatchObject141c74120 { const void* dispatch; };
extern const char DAT_142e2b208[];
void FUN_141c801f0(DispatchObject141c74120* self);

DispatchObject141c74120* FUN_141c74120(DispatchObject141c74120* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2b208;
    return self;
}
}   // namespace f4m_141c74120

// @f4 0x141c74150
namespace f4m_141c74150 {
struct DispatchObject141c74150 { const void* dispatch; };
extern const char DAT_142e2b208[];
void FUN_141c80240(DispatchObject141c74150* self);

DispatchObject141c74150* FUN_141c74150(DispatchObject141c74150* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2b208;
    return self;
}
}   // namespace f4m_141c74150

// @f4 0x141c74180
namespace f4m_141c74180 {
extern "C" extern const void* DAT_145c0c2b8[];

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

bool FUN_141c74180(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c2b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c74180

// @f4 0x141c74220
namespace f4m_141c74220 {
struct Inner_141c74220
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object_141c74220
{
    void FUN_141c74220(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74220* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74220::FUN_141c74220(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74220

// @f4 0x141c74230
namespace f4m_141c74230 {
// FUN_141c74230: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct Object_141c74230 {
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
    Inner_141c74230* inner;  // 58

    void FUN_141c74230(float a_value);
};

void Object_141c74230::FUN_141c74230(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74230

// @f4 0x141c74240
namespace f4m_141c74240 {
void FUN_141c74070();

void FUN_141c74240(void)
{
    FUN_141c74070();
    return;
}
}   // namespace f4m_141c74240

// @f4 0x141c74250
namespace f4m_141c74250 {
void FUN_141c64950();

void FUN_141c74250(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c74250

// @f4 0x141c74260
namespace f4m_141c74260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c74260(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74260

// @f4 0x141c742d0
namespace f4m_141c742d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c1d8;

class NiPSysInitialRotAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleCtlr::GetRTTI() const
{
    return &DAT_145c0c1d8;
}
}   // namespace f4m_141c742d0

// @f4 0x141c742e0
namespace f4m_141c742e0 {
struct Self141c742e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
void FUN_141c742e0(Self141c742e0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c742e0

// @f4 0x141c742f0
namespace f4m_141c742f0 {
// NiPSysInitialRotAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b448;  // NiPSysInitialRotAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c742f0
{
	explicit ContextSave_FUN_141c742f0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysInitialRotAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c742f0(NiPSysInitialRotAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c742f0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysInitialRotAngleVarCtlr), 0, false);
	NiPSysInitialRotAngleVarCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysInitialRotAngleVarCtlr*)memory;
		clone->vtbl = &DAT_142e2b448;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c742f0

// @f4 0x141c743d0
namespace f4m_141c743d0 {
void FUN_141c7fed0();

void FUN_141c743d0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c743d0

// @f4 0x141c743e0
namespace f4m_141c743e0 {
void FUN_141c7ff10();

void FUN_141c743e0(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c743e0

// @f4 0x141c743f0
namespace f4m_141c743f0 {
void FUN_141c7ffc0();

void FUN_141c743f0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c743f0

// @f4 0x141c74400
namespace f4m_141c74400 {
void FUN_141c7ffd0();

void FUN_141c74400(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c74400

// @f4 0x141c74410
namespace f4m_141c74410 {
void FUN_141c7ffe0();

void FUN_141c74410(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c74410

// @f4 0x141c744d0
namespace f4m_141c744d0 {
struct DispatchObject141c744d0 { const void* dispatch; };
extern const char DAT_142e2b448[];
void FUN_141c801f0(DispatchObject141c744d0* self);

DispatchObject141c744d0* FUN_141c744d0(DispatchObject141c744d0* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2b448;
    return self;
}
}   // namespace f4m_141c744d0

// @f4 0x141c74500
namespace f4m_141c74500 {
struct DispatchObject141c74500 { const void* dispatch; };
extern const char DAT_142e2b448[];
void FUN_141c80240(DispatchObject141c74500* self);

DispatchObject141c74500* FUN_141c74500(DispatchObject141c74500* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2b448;
    return self;
}
}   // namespace f4m_141c74500

// @f4 0x141c74530
namespace f4m_141c74530 {
extern "C" extern const void* DAT_145c0c2b8[];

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

bool FUN_141c74530(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c2b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c74530

// @f4 0x141c745d0
namespace f4m_141c745d0 {
struct Inner_141c745d0
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c745d0
{
    void FUN_141c745d0(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c745d0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c745d0::FUN_141c745d0(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c745d0

// @f4 0x141c745e0
namespace f4m_141c745e0 {
// FUN_141c745e0: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c745e0 {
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

struct Object_141c745e0 {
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
    Inner_141c745e0* inner;  // 58

    void FUN_141c745e0(float a_value);
};

void Object_141c745e0::FUN_141c745e0(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c745e0

// @f4 0x141c745f0
namespace f4m_141c745f0 {
void FUN_141c74420();

void FUN_141c745f0(void)
{
    FUN_141c74420();
    return;
}
}   // namespace f4m_141c745f0

// @f4 0x141c74600
namespace f4m_141c74600 {
void FUN_141c64950();

void FUN_141c74600(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c74600

// @f4 0x141c74610
namespace f4m_141c74610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c74610(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74610

// @f4 0x141c74680
namespace f4m_141c74680 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c1f0;

class NiPSysInitialRotAngleVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleVarCtlr::GetRTTI() const
{
    return &DAT_145c0c1f0;
}
}   // namespace f4m_141c74680

// @f4 0x141c74690
namespace f4m_141c74690 {
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void FUN_141c74690(void* self, float a1)
{
    *(float*)((char*)self + 0x3c) = a1;
}
}   // namespace f4m_141c74690

// @f4 0x141c746a0
namespace f4m_141c746a0 {
// NiPSysInitialRotSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b688;  // NiPSysInitialRotSpeedCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c746a0
{
	explicit ContextSave_FUN_141c746a0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c746a0(NiPSysInitialRotSpeedCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c746a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysInitialRotSpeedCtlr), 0, false);
	NiPSysInitialRotSpeedCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysInitialRotSpeedCtlr*)memory;
		clone->vtbl = &DAT_142e2b688;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c746a0

// @f4 0x141c74780
namespace f4m_141c74780 {
void FUN_141c7fed0();

void FUN_141c74780(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c74780

// @f4 0x141c74790
namespace f4m_141c74790 {
void FUN_141c7ff10();

void FUN_141c74790(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c74790

// @f4 0x141c747a0
namespace f4m_141c747a0 {
void FUN_141c7ffc0();

void FUN_141c747a0(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c747a0

// @f4 0x141c747b0
namespace f4m_141c747b0 {
void FUN_141c7ffd0();

void FUN_141c747b0(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c747b0

// @f4 0x141c747c0
namespace f4m_141c747c0 {
// src: PC_PDB_2019 0x141c747c0
class NiObject;

class NiPSysInitialRotSpeedCtlr
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: reasoned from the inherited equality check
extern "C" bool FUN_141c7ffe0(NiPSysInitialRotSpeedCtlr* controller, NiObject* pkObject);

// src: PC_PDB_2019 0x141c747c0
bool NiPSysInitialRotSpeedCtlr::IsEqual(NiObject* pkObject)
{
    return FUN_141c7ffe0(this, pkObject);
}
}   // namespace f4m_141c747c0

// @f4 0x141c747d0
namespace f4m_141c747d0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct NiPSysInitialRotSpeedCtlr;

void FUN_141c80240(NiPSysInitialRotSpeedCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysInitialRotSpeedCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysInitialRotSpeedCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysInitialRotSpeedCtlr* FUN_141c747d0()
{
    MemoryContextScope scope(0x3E);
    NiPSysInitialRotSpeedCtlr* controller =
        static_cast<NiPSysInitialRotSpeedCtlr*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(NiPSysInitialRotSpeedCtlr), 0, false));
    if (controller)
    {
        FUN_141c80240(controller);
        controller->NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace f4m_141c747d0

// @f4 0x141c74880
namespace f4m_141c74880 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2b688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c74880();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c74880()
{
    FUN_141c801f0(this);
    vftable = DAT_142e2b688;
    return this;
}
}   // namespace f4m_141c74880

// @f4 0x141c748b0
namespace f4m_141c748b0 {
struct DispatchObject141c748b0 { const void* dispatch; };
extern const char DAT_142e2b688[];
void FUN_141c80240(DispatchObject141c748b0* self);

DispatchObject141c748b0* FUN_141c748b0(DispatchObject141c748b0* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2b688;
    return self;
}
}   // namespace f4m_141c748b0

// @f4 0x141c748e0
namespace f4m_141c748e0 {
extern "C" extern const void* DAT_145c0c2b8[];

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

bool FUN_141c748e0(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c2b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c748e0

// @f4 0x141c74980
namespace f4m_141c74980 {
struct Inner_141c74980
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

struct Object_141c74980
{
    void FUN_141c74980(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74980* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74980::FUN_141c74980(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74980

// @f4 0x141c74990
namespace f4m_141c74990 {
// FUN_141c74990: sets the float at +0x30 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    float    value;  // 30
};

struct Object_141c74990 {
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
    Inner_141c74990* inner;  // 58

    void FUN_141c74990(float a_value);
};

void Object_141c74990::FUN_141c74990(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74990

// @f4 0x141c749a0
namespace f4m_141c749a0 {
void FUN_141c747d0();

void FUN_141c749a0(void)
{
    FUN_141c747d0();
    return;
}
}   // namespace f4m_141c749a0

// @f4 0x141c749b0
namespace f4m_141c749b0 {
void FUN_141c64950();

void FUN_141c749b0(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c749b0

// @f4 0x141c749c0
namespace f4m_141c749c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c749c0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c749c0

// @f4 0x141c74a30
namespace f4m_141c74a30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c208;

class NiPSysInitialRotSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedCtlr::GetRTTI() const
{
    return &DAT_145c0c208;
}
}   // namespace f4m_141c74a30

// @f4 0x141c74a40
namespace f4m_141c74a40 {
// movss dword ptr [rcx + 0x30], xmm1. // src: reasoned name

void FUN_141c74a40(void* self, float a1)
{
    *(float*)((char*)self + 0x30) = a1;
}
}   // namespace f4m_141c74a40

// @f4 0x141c74a50
namespace f4m_141c74a50 {
// NiPSysInitialRotSpeedVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b8c8;  // NiPSysInitialRotSpeedVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c74a50
{
	explicit ContextSave_FUN_141c74a50(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c74a50(NiPSysInitialRotSpeedVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c74a50 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysInitialRotSpeedVarCtlr), 0, false);
	NiPSysInitialRotSpeedVarCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysInitialRotSpeedVarCtlr*)memory;
		clone->vtbl = &DAT_142e2b8c8;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c74a50

// @f4 0x141c74b30
namespace f4m_141c74b30 {
void FUN_141c7fed0();

void FUN_141c74b30(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c74b30

// @f4 0x141c74b40
namespace f4m_141c74b40 {
void FUN_141c7ff10();

void FUN_141c74b40(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c74b40

// @f4 0x141c74b50
namespace f4m_141c74b50 {
void FUN_141c7ffc0();

void FUN_141c74b50(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c74b50

// @f4 0x141c74b60
namespace f4m_141c74b60 {
void FUN_141c7ffd0();

void FUN_141c74b60(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c74b60

// @f4 0x141c74b70
namespace f4m_141c74b70 {
void FUN_141c7ffe0();

void FUN_141c74b70(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c74b70

// @f4 0x141c74c30
namespace f4m_141c74c30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2b8c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c74c30();
};
// Base class constructor.
void FUN_141c801f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c74c30()
{
    FUN_141c801f0(this);
    vftable = DAT_142e2b8c8;
    return this;
}
}   // namespace f4m_141c74c30

// @f4 0x141c74c60
namespace f4m_141c74c60 {
struct DispatchObject141c74c60 { const void* dispatch; };
extern const char DAT_142e2b8c8[];
void FUN_141c80240(DispatchObject141c74c60* self);

DispatchObject141c74c60* FUN_141c74c60(DispatchObject141c74c60* self)
{
    FUN_141c80240(self);
    self->dispatch = DAT_142e2b8c8;
    return self;
}
}   // namespace f4m_141c74c60

// @f4 0x141c74c90
namespace f4m_141c74c90 {
extern "C" extern const void* DAT_145c0c2b8[];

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

bool FUN_141c74c90(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0c2b8) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c74c90

// @f4 0x141c74d30
namespace f4m_141c74d30 {
struct Inner_141c74d30
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct Object_141c74d30
{
    void FUN_141c74d30(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74d30* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74d30::FUN_141c74d30(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74d30

// @f4 0x141c74d40
namespace f4m_141c74d40 {
// FUN_141c74d40: sets the float at +0x34 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    float    value;  // 34
};

struct Object_141c74d40 {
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
    Inner_141c74d40* inner;  // 58

    void FUN_141c74d40(float a_value);
};

void Object_141c74d40::FUN_141c74d40(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74d40

// @f4 0x141c74d50
namespace f4m_141c74d50 {
void FUN_141c74b80();

void FUN_141c74d50(void)
{
    FUN_141c74b80();
    return;
}
}   // namespace f4m_141c74d50

// @f4 0x141c74d60
namespace f4m_141c74d60 {
void FUN_141c64950();

void FUN_141c74d60(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c74d60

// @f4 0x141c74d70
namespace f4m_141c74d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c74d70(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74d70

// @f4 0x141c74de0
namespace f4m_141c74de0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c220;

class NiPSysInitialRotSpeedVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedVarCtlr::GetRTTI() const
{
    return &DAT_145c0c220;
}
}   // namespace f4m_141c74de0

// @f4 0x141c74df0
namespace f4m_141c74df0 {
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void FUN_141c74df0(void* self, float a1)
{
    *(float*)((char*)self + 0x34) = a1;
}
}   // namespace f4m_141c74df0

// @f4 0x141c74e00
namespace f4m_141c74e00 {
// NiPSysModifierActiveCtlr::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80b90(void* self);
void FUN_141c80810(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2bb08;  // NiPSysModifierActiveCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c74e00
{
	explicit ContextSave_FUN_141c74e00(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysModifierActiveCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c74e00(NiPSysModifierActiveCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c74e00 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysModifierActiveCtlr), 0, false);
	NiPSysModifierActiveCtlr* clone;
	if (memory) {
		FUN_141c80b90(memory);
		clone = (NiPSysModifierActiveCtlr*)memory;
		clone->vtbl = &DAT_142e2bb08;
	} else
		clone = 0;
	FUN_141c80810(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c74e00

// @f4 0x141c74ee0
namespace f4m_141c74ee0 {
void FUN_141c80820();

void FUN_141c74ee0(void)
{
    FUN_141c80820();
    return;
}
}   // namespace f4m_141c74ee0

// @f4 0x141c74ef0
namespace f4m_141c74ef0 {
void FUN_141c80860();

void FUN_141c74ef0(void)
{
    FUN_141c80860();
    return;
}
}   // namespace f4m_141c74ef0

// @f4 0x141c74f00
namespace f4m_141c74f00 {
void FUN_141c80910();

void FUN_141c74f00(void)
{
    FUN_141c80910();
    return;
}
}   // namespace f4m_141c74f00

// @f4 0x141c74f10
namespace f4m_141c74f10 {
// src: PC_PDB_2019 0x141c74f10
class NiStream;

class NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c74f10
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}
}   // namespace f4m_141c74f10

// @f4 0x141c74f20
namespace f4m_141c74f20 {
void FUN_141c80930();

void FUN_141c74f20(void)
{
    FUN_141c80930();
    return;
}
}   // namespace f4m_141c74f20

// @f4 0x141c74fe0
namespace f4m_141c74fe0 {
// Particle-system controller that switches a modifier on and off.  src: RTTI
class NiPSysModifierActiveCtlr {
public:
    NiPSysModifierActiveCtlr* FUN_141c74fe0();

    const void* const* vtable;
};

extern const void* DAT_142e2bb08[];

// NiPSysModifierBoolCtlr constructor.
void FUN_141c80b40(NiPSysModifierActiveCtlr* controller);

// Constructor: builds the bool-controller base, then installs this class's vtable.
NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr::FUN_141c74fe0()
{
    FUN_141c80b40(this);
    vtable = DAT_142e2bb08;
    return this;
}
}   // namespace f4m_141c74fe0
