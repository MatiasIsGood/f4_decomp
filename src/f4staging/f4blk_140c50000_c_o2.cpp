// src/f4staging/f4blk_140c50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140c5c040
namespace f4m_140c5c040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5c040(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5c040

// @f4 0x140c5c090
namespace f4m_140c5c090 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2ee18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c5c090();
};
// Base class constructor.
void FUN_140c4e360(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c5c090()
{
    FUN_140c4e360(this);
    vftable = DAT_142d2ee18;
    return this;
}
}   // namespace f4m_140c5c090

// @f4 0x140c5c0c0
namespace f4m_140c5c0c0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2ee18[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c5c0c0_Tls {
    uint32_t prev;
    _140c5c0c0_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5c0c0_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5c0c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5c0c0(void* a, void* b, void* c) {
    _140c5c0c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5c0c0_Obj* obj = (_140c5c0c0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d2ee18;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5c0c0

// @f4 0x140c5c320
namespace f4m_140c5c320 {
char* FUN_142936c62(char*, uint32_t, char*, char*, uint32_t);
extern char DAT_1436cc750[];
extern char DAT_143786c08[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c5c320(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = FUN_142936c62(value1, 0, DAT_143786c08, DAT_1436cc750, 0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace f4m_140c5c320

// @f4 0x140c5c370
namespace f4m_140c5c370 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5c370(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c370

// @f4 0x140c5c3f0
namespace f4m_140c5c3f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5c3f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c3f0

// @f4 0x140c5c470
namespace f4m_140c5c470 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5c470(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c470

// @f4 0x140c5c500
namespace f4m_140c5c500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5c500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5c500

// @f4 0x140c5c520
namespace f4m_140c5c520 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5c520(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5c520

// @f4 0x140c5c570
namespace f4m_140c5c570 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5c570 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5c570 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5c570* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c5c570* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5c570(void* context, Entry140c5c570** item)
{
    EntryManager140c5c570* manager = DAT_1438ccfd0;
    Entry140c5c570* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5c570

// @f4 0x140c5c5c0
namespace f4m_140c5c5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5c5c0(ManagedObject* const& object)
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
}   // namespace f4m_140c5c5c0

// @f4 0x140c5c620
namespace f4m_140c5c620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5c620(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5c620

// @f4 0x140c5c670
namespace f4m_140c5c670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5c670(ManagedObject* const& object)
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
}   // namespace f4m_140c5c670

// @f4 0x140c5c6d0
namespace f4m_140c5c6d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c5c810(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c5c6d0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c5c810(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c5c6d0

// @f4 0x140c5c740
namespace f4m_140c5c740 {
class TESObjectREFR;

void FUN_140c5c6d0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c5c740();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c5c740()
{
    unk18++;
    FUN_140c5c6d0(this);
    unk18--;
}
}   // namespace f4m_140c5c740

// @f4 0x140c5c760
namespace f4m_140c5c760 {
struct UpdateArgs;

// Node whose processing depth is tracked in a byte at 0x18.
struct ProcessedNode
{
    uint8_t headerData[0x18];
    uint8_t depth;  // 0x18
};

// Object exposing its node through slot 7.
class NodeOwner
{
public:
    virtual ~NodeOwner();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ProcessedNode* GetNode();
};

void FUN_140c5c6d0(ProcessedNode* node, UpdateArgs* args);

// Updates the owner's node, marking it as in progress for the duration.
void FUN_140c5c760(NodeOwner* owner, UpdateArgs* args)
{
    ProcessedNode* node = owner->GetNode();
    if (node)
    {
        ++node->depth;
        FUN_140c5c6d0(node, args);
        --node->depth;
    }
}
}   // namespace f4m_140c5c760

// @f4 0x140c5c810
namespace f4m_140c5c810 {
struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int v103();
};

struct Obj {
};

struct Holder {
    Obj* obj;
};

extern float DAT_14372dac0;

float FUN_140078da0(Sub* sub, void* target);
float FUN_140c4eb90(Obj* obj);
void FUN_140c4ede0(Obj* obj, int flag);

struct Ctx {
    Obj* obj;
    void* target;

    int FUN_140c5c810(Holder* holder);
};

int Ctx::FUN_140c5c810(Holder* holder)
{
    Obj* obj = holder->obj;
    if (obj && obj != this->obj)
    {
        Sub* sub = *(Sub**)((uint8_t*)obj + 0x48);
        if (sub->v103() == 0 || sub->v103() == 0xd)
        {
            Obj* selfObj = this->obj;
            float scale = DAT_14372dac0;
            float dist = FUN_140078da0(sub, this->target);
            if (dist > FUN_140c4eb90(selfObj) * scale)
                return 1;
            FUN_140c4ede0(holder->obj, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140c5c810

// @f4 0x140c5c8d0
namespace f4m_140c5c8d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DispelEffect;

void FUN_140c4e550(DispelEffect* object);  // DispelEffect's destructor

// src: RTTI (slot 0 of DispelEffect's vtable, .?AVDispelEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DispelEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5c8d0

// @f4 0x140c5c9a0
namespace f4m_140c5c9a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5c9a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c9a0

// @f4 0x140c5c9f0
namespace f4m_140c5c9f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5c9f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5c9f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5c9f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5c9f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5c9f0(void* context, Entry140c5c9f0** item)
{
    EntryManager140c5c9f0* manager = DAT_1458cd0a0;
    Entry140c5c9f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5c9f0

// @f4 0x140c5ca40
namespace f4m_140c5ca40 {
// src: PDB 1.10.155
struct Actor;
struct MagicItem;
struct EffectItem;
struct ActorValueInfo;

// src: PDB 1.10.155
struct EffectSetting {
    char pad0[0xcc];
    float fSecondaryAVWeight;                 // 0xcc
    char pad1[0x28];                          // 0xd0..
    const ActorValueInfo* pSecondaryAV;       // 0xf8
};

// ValueModifierEffect ctor.  src: PDB 1.10.155
extern void FUN_140c8a820(void* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
// ActiveEffect::QEffectSetting.  src: PDB 1.10.155
extern EffectSetting* FUN_140c4eb80(void* self);

// DualValueModifierEffect_vtbl.  src: PDB 1.10.155
extern const unsigned char DAT_142d2f018[];

// src: PDB 1.10.155
struct ValueModifierEffect {
    const void* __vftable;                    // 0x00
    char pad[0xa0];                           // 0x08..
};

// src: PDB 1.10.155
struct DualValueModifierEffect : ValueModifierEffect {
    const ActorValueInfo* pSecondaryActorValue; // 0xa8
    float fSecondaryAVWeight;                   // 0xb0
};

// DualValueModifierEffect::DualValueModifierEffect  src: PDB 1.10.155
DualValueModifierEffect* FUN_140c5ca40(DualValueModifierEffect* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    FUN_140c8a820(self, apCaster, apSpell, apEffect);
    self->__vftable = DAT_142d2f018;
    self->pSecondaryActorValue = FUN_140c4eb80(self)->pSecondaryAV;
    EffectSetting* setting = FUN_140c4eb80(self);
    if (setting->pSecondaryAV != nullptr) {
        self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_load_ss(&setting->fSecondaryAVWeight));
        return self;
    }
    self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_setzero_ps());
    return self;
}
}   // namespace f4m_140c5ca40

// @f4 0x140c5cac0
namespace f4m_140c5cac0 {
struct Object;
struct Localm18;
struct Localm28;
class Type3_8;
class Type4_8;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0x60];
	Memberb0_Object kb0;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Localm28
{
	char pad00[0x8];
	Type3_8* p8;
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

unsigned __int64 FUN_140c6cc60(unsigned __int64);
void FUN_140c4e860(Object*, unsigned __int64, unsigned __int64);
void FUN_1402f7b50(void*, unsigned __int64, unsigned int);
void FUN_140560d00(unsigned int, unsigned __int64, void*, void*, void*);

void FUN_140c5cac0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	Localm18 kLocalm18;
	unsigned __int64 v0;
	if (auiArg2)
	{
	unsigned __int64 r0 = FUN_140c6cc60(auiArg2);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c4e860(apThis, auiArg1, auiArg2);
	if (auiArg1)
	{
	FUN_1402f7b50(&kLocalm18, apThis->u48, 0);
	FUN_1402f7b50(&kLocalm28, v0, 0);
	FUN_140560d00(0x1f, auiArg1, &kLocalm18, &kLocalm28, &apThis->kb0);
	Type3_8* v1 = kLocalm28.p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type4_8* v2 = kLocalm18.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
}
}   // namespace f4m_140c5cac0

// @f4 0x140c5cba0
namespace f4m_140c5cba0 {
// Saves the effect as any active effect, then the value at +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void FUN_140d0a110(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            FUN_140d0a110(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void FUN_140c4f3d0(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DualValueModifierEffect; base ValueModifierEffect); the value is named by its offset
class DualValueModifierEffect : public ActiveEffect
{
public:
    void FUN_140c5cba0(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0xA8];
    float unknown0B0;   // 0B0
};

void DualValueModifierEffect::FUN_140c5cba0(BGSSaveFormBuffer* buffer) const
{
    ActiveEffect::FUN_140c4f3d0(buffer);
    buffer->Write(unknown0B0);
}
}   // namespace f4m_140c5cba0

// @f4 0x140c5cc00
namespace f4m_140c5cc00 {
struct Object;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0_Object kb0;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140c4f660(Object*);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140c5cc00(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x5c;
	FUN_140c4f660(apThis);
	FUN_140d06e20(auiArg1, &apThis->kb0, 4, 4);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_140c5cc00

// @f4 0x140c5cd40
namespace f4m_140c5cd40 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* FUN_140c5cd40(Obj* self) { return self->m_value; }
}   // namespace f4m_140c5cd40

// @f4 0x140c5cd50
namespace f4m_140c5cd50 {
extern float DAT_142c48d60;

class EffectSetting
{
public:
    uint8_t pad70[0x70];
    uint32_t flags;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Slot10();
    virtual void* Slot11();
    virtual void* Slot12();
    virtual void* Slot13();
    virtual void* Slot14();
    virtual void* Slot15();
    virtual void* Slot16();
    virtual void* Slot17();
    virtual void* Slot18();
    virtual void* Slot19();
    virtual void* Slot20();
    virtual void* Slot21();
    virtual void* Slot22();
    virtual void* Slot23();
    virtual void* Slot24();
    virtual void* Slot25();
    virtual void* Slot26();
    virtual void* Slot27();
    virtual void* Slot28();
    virtual void* Slot29();
    virtual void* Slot30();
    virtual void* Slot31();
    virtual void* Slot32();
    virtual void* Slot33();
    virtual void* Slot34();
    virtual float GetPrimaryMagnitude() const;
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

// src: PC_PDB_2019 0x140c5cd50
class DualValueModifierEffect : public ActiveEffect
{
public:
    float GetSecondaryMagnitude() const;
};

float DualValueModifierEffect::GetSecondaryMagnitude() const
{
    const EffectSetting* setting = QEffectSetting();
    uint32_t flags = setting->flags;
    uint32_t shifted = flags >> 10;
    uint8_t bit = static_cast<uint8_t>(shifted);
    if (bit & 1)
        return DAT_142c48d60;
    return GetPrimaryMagnitude() * GetMagnitude();
}
}   // namespace f4m_140c5cd50

// @f4 0x140c5cdb0
namespace f4m_140c5cdb0 {
// FUN_140c5cdb0: returns the float at +0xB0.
// src: reasoned (name unknown)
struct Object_140c5cdb0 {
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
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0

    float FUN_140c5cdb0();
};

float Object_140c5cdb0::FUN_140c5cdb0()
{
    return value;
}
}   // namespace f4m_140c5cdb0

// @f4 0x140c5cf60
namespace f4m_140c5cf60 {
struct DualValueModifierEffect;

struct DualValueModifierEffect
{
    void ModifyActorValue(void*, float, void*);

    virtual void unknown000();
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void* unknown110();
    virtual float unknown118();

};

void FUN_140c8b180(DualValueModifierEffect*, void*, float, void*);  // ValueModifierEffect::ModifyActorValue (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void DualValueModifierEffect::ModifyActorValue(void* actor, float modifier, void* overrideActorValue)
{
    void* object;
    float amount;

    if (actor != NULL)
    {
        FUN_140c8b180(this, actor, modifier, overrideActorValue);
        object = this->unknown110();
        if (object != NULL)
        {
            amount = this->unknown118();
            FUN_140c8b180(this, actor, amount * modifier, object);
        }
    }
}
}   // namespace f4m_140c5cf60

// @f4 0x140c5cff0
namespace f4m_140c5cff0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5cff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5cff0
