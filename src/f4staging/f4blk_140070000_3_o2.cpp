// src/f4staging/f4blk_140070000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x140073010
namespace f4m_140073010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140073010(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140073010

// @f4 0x140073060
namespace f4m_140073060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140073060(ManagedObject* const& object)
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
}   // namespace f4m_140073060

// @f4 0x140073100
namespace f4m_140073100 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* initState);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140073100)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140073100)(void* item, void* userData);

extern "C" void FUN_1400718c0(BSSimpleList<void*>* self, void* const* item, AllocFn_140073100 alloc, void* userData);

namespace sl_140073100 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140073100

extern "C" void FUN_140073100(BSSimpleList<void*>* self, void* const item, CmpFn_140073100 cmp, AllocFn_140073100 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                FUN_1400718c0(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140073100::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140073100::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140073100

// @f4 0x1400732f0
namespace f4m_1400732f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140071ee0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1400732f0(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140071ee0(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140071ee0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1400732f0

// @f4 0x140073520
namespace f4m_140073520 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x8];
	void** pVtable78;
	void** pVtable80;
};
extern void* DAT_142c4e768[];
extern void* DAT_142c4eb98[];
extern void* DAT_142c4ebe8[];
extern void* DAT_142c4ec30[];
void FUN_140078cf0(Object* apThis);
void FUN_140077740(Object* apThis);

void FUN_140073520(Object* apThis)
{
	apThis->pVtable = DAT_142c4e768;
	apThis->pVtable68 = DAT_142c4eb98;
	apThis->pVtable78 = DAT_142c4ebe8;
	apThis->pVtable80 = DAT_142c4ec30;
	FUN_140078cf0(apThis);
	FUN_140077740(apThis);
}
}   // namespace f4m_140073520

// @f4 0x140073570
namespace f4m_140073570 {
void FUN_140077730(void*);

struct S3570 {
    char pad[0xd0];
    int d0;
    int d4;
    int d8;
    int dc;
    int e0;
    int e4;
    int e8;
    char pad2[0xf0 - 0xec];
    uint64_t f0, f8;
};

void FUN_140073570(S3570* self)
{
    self->d0 = -1;
    self->dc = -1;
    self->e4 = 6;
    self->d8 = 3;
    self->e0 = 5;
    self->d4 = 0;
    self->e8 = 0;
    self->f0 = 0;
    self->f8 = 0;
    FUN_140077730(self);
}
}   // namespace f4m_140073570

// @f4 0x1400735d0
namespace f4m_1400735d0 {
extern "C" void FUN_140078cf0(void* self);
// src: PC_PDB_2019 0x1400735d0
void FUN_1400735d0(void* self) { FUN_140078cf0(self); }
}   // namespace f4m_1400735d0

// @f4 0x1400735e0
namespace f4m_1400735e0 {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* FUN_140153690(int);};
class EnchantmentItem:public TESForm{};class BGSListForm:public TESForm{};
void FUN_1401549f0(unsigned&,void*);TESForm* FUN_140152c90(unsigned);
class Object:public TESForm{public:char unknown18[0xd8];EnchantmentItem* enchantment;BGSListForm* list;void FUN_140077d70();void FUN_1400735e0();};
void Object::FUN_1400735e0(){if(IsDeleted())return;FUN_140077d70();EnchantmentItem* e=enchantment;unsigned id=(unsigned)(size_t)e;if(id){FUN_1401549f0(id,FUN_140153690(-1));e=dynamic_cast<EnchantmentItem*>(FUN_140152c90(id));}enchantment=e;BGSListForm* l=list;id=(unsigned)(size_t)l;if(id){FUN_1401549f0(id,FUN_140153690(-1));l=dynamic_cast<BGSListForm*>(FUN_140152c90(id));}list=l;}
}   // namespace f4m_1400735e0

// @f4 0x1400736c0
namespace f4m_1400736c0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;  // 1a
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObject : public TESForm
{
public:
    uint8_t unk20[0x2cf - 0x20];
    uint8_t unk2cf;  // 2cf
};

class MagicItem;

struct MagicItemVtbl1400736c0
{
    void* unk000[0x338 / 8];
    int (*vf338)(const MagicItem* item);
    void* unk340;
    int (*vf348)(const MagicItem* item);
    void* unk350;
    int (*vf358)(const MagicItem* item);
};

class MagicItem
{
public:
    MagicItemVtbl1400736c0* vtbl;
};

bool HasUnitMagicItemModes(const MagicItem* item);

// Tests whether the magic item can be used with the given form, by the form's type.
// src: reasoned name unknown; kept as the placeholder.
bool FUN_1400736c0(const MagicItem* item, TESForm* form)
{
    TESObject* object = dynamic_cast<TESObject*>(form);
    bool result = false;
    if (object)
    {
        int type = object->formType;
        switch (type)
        {
        case 0x1d:
            result = item->vtbl->vf348(item) == 0 && item->vtbl->vf358(item) == 0;
            break;
        case 0x2b:
            if (object->unk2cf == 8)
                result = item->vtbl->vf338(item) == 0xc;
            else
                result = HasUnitMagicItemModes(item);
            break;
        case 0x2c:
        case 0x2d:
            result = HasUnitMagicItemModes(item);
            break;
        case 0x5a:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400736c0

// @f4 0x140073780
namespace f4m_140073780 {
// EffectArchetypes::ArchetypeID // src: PDB 1.10.155
typedef int ArchetypeID;

// EffectSetting::EffectSettingData (minimal, offsets from disassembly) // src: PDB 1.10.155
struct EffectSettingData
{
    unsigned int iFlags;          // offset 0x00
    float fBaseCost;              // offset 0x04
    void* pAssociatedForm;        // offset 0x08
    void* pAssociatedSkill;       // offset 0x10
    void* pResistVariable;        // offset 0x18
    int16_t iNumCounterEffects;   // offset 0x20
    int16_t pad22;                // offset 0x22
    void* pLight;                 // offset 0x28
    float fTaperWeight;           // offset 0x30
    void* pEffectShader;          // offset 0x38
    void* pEnchantEffect;         // offset 0x40
    int iMinimumSkill;            // offset 0x48
    int iSpellmakingArea;         // offset 0x4C
    float fSpellmakingChargeTime; // offset 0x50
    float fTaperCurve;            // offset 0x54
    float fTaperDuration;         // offset 0x58
    float fSecondaryAVWeight;     // offset 0x5C
    ArchetypeID eArchetype;       // offset 0x60
    void* pPrimaryAV;             // offset 0x68
    void* pProjectileBase;        // offset 0x70 -- but disassembly shows [rdx+0x70] = iFlags
};

// EffectSetting (minimal, offsets from disassembly) // src: PDB 1.10.155
// [rdx+0x70] = iFlags, [rdx+0xd0] = eArchetype
// EffectSetting inherits TESForm, TESFullName, BGSMenuDisplayObject, BGSKeywordForm
// then has pFilterValidationFunction (8), pFilterValidationItem (8), then data
struct EffectSetting
{
    char _pad0[0x70];             // base classes + function pointers
    EffectSettingData data;       // starts at 0x70 (iFlags at 0x70, eArchetype at 0xD0)
};

// BSTArray<EffectItem*, BSTArrayHeapAllocator> layout:
// BSTArrayHeapAllocator: void* data (8) + uint32_t capacity (4) + 4 padding = 16 bytes
// BSTArrayBase: uint32_t size (4)
// Total: 20 bytes, but aligned to 8 = 24 bytes
// EnchantmentItem inherits MagicItem which inherits TESBoundObject, TESFullName, BGSKeywordForm
// listOfEffects is the first field of MagicItem after base classes
// [rcx+0xa8] = listOfEffects.size
struct EnchantmentItem
{
    char _pad0[0x98];             // base classes up to listOfEffects start
    BSTArrayHeapAllocator listOfEffects_alloc;  // offset 0x98: data (8) + capacity (4) + pad (4) = 16
    BSTArrayBase listOfEffects_base;            // offset 0xa8: size (4)
};

// Callees from pack.json
int __fastcall FUN_14006c410(int a1); // EffectArchetypes::GetAssociatedFormType // src: PDB 1.10.155
bool __fastcall FUN_1400789e0(EnchantmentItem* a1, int a2); // MagicItem::HasEffect // src: PDB 1.10.155

// EnchantmentItem::CanAddEffect // src: PDB 1.10.155
bool __fastcall FUN_140073780(EnchantmentItem* a_this, EffectSetting* apEffect)
{
    if (a_this->listOfEffects_base.size != 0)
    {
        if ((unsigned int)FUN_14006c410(apEffect->data.eArchetype) != 0)
        {
            if (((unsigned char)((unsigned int)apEffect->data.iFlags >> 0x12)) & 1)
            {
                return FUN_1400789e0(a_this, 0x40000) == 0;
            }
        }
    }
    return true;
}
}   // namespace f4m_140073780

// @f4 0x1400737f0
namespace f4m_1400737f0 {
// The flag word at +0x70: the 0x40000 bit is bit 18.
struct UnkFlagWord
{
    uint32_t unkBits : 18;   // bits 00-11
    uint32_t flag40000 : 1;  // bit 12
    uint32_t unkRest : 13;   // bits 13-1F
};

// The object the check reads its flags and its id from.
struct UnkFlagSource
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    UnkFlagWord unk070; // 070
    uint32_t unk074; // 074
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint32_t unk0D0; // 0D0
};

// The other object: only its dword at 0xA8 matters here.
struct UnkFlagQuery
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint32_t unk0A8; // 0A8
};

int32_t FUN_14006c410(uint32_t id);
bool FUN_1400789e0(UnkFlagQuery* target, uint32_t flags);

// Whether the owner's id is live and carries the 0x40000 bit, and the target does
// not itself answer for that flag.
bool FUN_1400737f0(UnkFlagSource* owner, UnkFlagQuery* target)
{
    bool result = true;
    if (target->unk0A8 != 0 && FUN_14006c410(owner->unk0D0) && static_cast<bool>(owner->unk070.flag40000))
        result = !FUN_1400789e0(target, 0x40000);
    return result;
}
}   // namespace f4m_1400737f0

// @f4 0x140073860
namespace f4m_140073860 {
// An object whose dword at 0xD8 is handed to the follow-up call.
struct UnkHeldValueOwner
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0

    uint32_t unkD8; // 0D8
};

void FUN_140077820(UnkHeldValueOwner* owner, uint32_t value);

// Stores the value and lets the follow-up call refresh what depends on it.
void FUN_140073860(UnkHeldValueOwner* owner, uint32_t value)
{
    owner->unkD8 = value;
    FUN_140077820(owner, value);
}
}   // namespace f4m_140073860

// @f4 0x140073880
namespace f4m_140073880 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual void ReservedSlot103() = 0;
    virtual void ReservedSlot104() = 0;
    virtual void ReservedSlot105() = 0;
    virtual void FUN_140073880(int32_t value);
    virtual void ReservedSlot107() = 0;
    virtual bool CanUpdateValue() const = 0;
};
extern void FUN_140077830(EnchantmentItem* item, int32_t value);

// src: RTTI for EnchantmentItem, virtual slot 106; updates the stored value when permitted.
void EnchantmentItem::FUN_140073880(int32_t value)
{
    if (CanUpdateValue()) {
        *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(this) + 0xe0) = value;
        FUN_140077830(this, value);
    }
}
}   // namespace f4m_140073880

// @f4 0x1400738c0
namespace f4m_1400738c0 {
extern "C" {
    void* FUN_14006b1f0();
}

void* FUN_1400738c0()
{
    void* p = FUN_14006b1f0();
    return *(void**)((char*)p + 0xb8);
}
}   // namespace f4m_1400738c0

// @f4 0x1400738e0
namespace f4m_1400738e0 {
// MagicItem::Data // src: PDB 1.10.155
struct MagicItemData
{
    int iCostOverride;              // 0x00
    unsigned int iFlags;            // 0x04
};

// EnchantmentItem::Data : MagicItem::Data // src: PDB 1.10.155
struct EnchantmentItemData : MagicItemData
{
    int eCastingType;               // 0x08
    int iChargeOverride;            // 0x0C
    int eDelivery;                  // 0x10
    int eSpellType;                 // 0x14
    float fChargeTime;              // 0x18
    void* pBaseEnchantment;         // 0x20
    void* pWornRestrictions;        // 0x28
};

// The effect flags dword; its top byte holds one flag per bit. // src: reasoned
struct EffectSettingFlags
{
    unsigned char ucLow;                  // 0x00
    unsigned char ucMid;                  // 0x01
    unsigned char ucHigh;                 // 0x02
    unsigned char ucNoChargeTime : 1;     // 0x03: bit 0x01000000 of the flags
    unsigned char : 7;
};

// EffectSetting::EffectSettingData // src: PDB 1.10.155
struct EffectSettingData
{
    EffectSettingFlags flags;               // 0x00
    float fBaseCost;                        // 0x04
    void* pAssociatedForm;                  // 0x08
    void* pAssociatedSkill;                 // 0x10
    void* pResistVariable;                  // 0x18
    __int16 iNumCounterEffects;             // 0x20
    char pad22[6];                          // 0x22
    void* pLight;                           // 0x28
    float fTaperWeight;                     // 0x30
    void* pEffectShader;                    // 0x38
    void* pEnchantEffect;                   // 0x40
    int iMinimumSkill;                      // 0x48
    int iSpellmakingArea;                   // 0x4C
    float fSpellmakingChargeTime;           // 0x50
};

// EffectSetting: TESForm and its components, two filter pointers, then the data // src: PDB 1.10.155
struct EffectSetting
{
    char _pad0[0x70];
    EffectSettingData data;                 // 0x70
};

// EffectItemData // src: PDB 1.10.155
struct EffectItemData
{
    float fMagnitude;               // 0x00
    int iArea;                      // 0x04
    int iDuration;                  // 0x08
};

// EffectItem // src: PDB 1.10.155
struct EffectItem
{
    EffectItemData data;                    // 0x00
    char pad0c[4];                          // 0x0C
    EffectSetting* pEffectSetting;          // 0x10
};

// EnchantmentItem : MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: RTTI
struct EnchantmentItem
{
    virtual void pad_0() {}   virtual void pad_1() {}   virtual void pad_2() {}   virtual void pad_3() {}
    virtual void pad_4() {}   virtual void pad_5() {}   virtual void pad_6() {}   virtual void pad_7() {}
    virtual void pad_8() {}   virtual void pad_9() {}   virtual void pad_10() {}  virtual void pad_11() {}
    virtual void pad_12() {}  virtual void pad_13() {}  virtual void pad_14() {}  virtual void pad_15() {}
    virtual void pad_16() {}  virtual void pad_17() {}  virtual void pad_18() {}  virtual void pad_19() {}
    virtual void pad_20() {}  virtual void pad_21() {}  virtual void pad_22() {}  virtual void pad_23() {}
    virtual void pad_24() {}  virtual void pad_25() {}  virtual void pad_26() {}  virtual void pad_27() {}
    virtual void pad_28() {}  virtual void pad_29() {}  virtual void pad_30() {}  virtual void pad_31() {}
    virtual void pad_32() {}  virtual void pad_33() {}  virtual void pad_34() {}  virtual void pad_35() {}
    virtual void pad_36() {}  virtual void pad_37() {}  virtual void pad_38() {}  virtual void pad_39() {}
    virtual void pad_40() {}  virtual void pad_41() {}  virtual void pad_42() {}  virtual void pad_43() {}
    virtual void pad_44() {}  virtual void pad_45() {}  virtual void pad_46() {}  virtual void pad_47() {}
    virtual void pad_48() {}  virtual void pad_49() {}  virtual void pad_50() {}  virtual void pad_51() {}
    virtual void pad_52() {}  virtual void pad_53() {}  virtual void pad_54() {}  virtual void pad_55() {}
    virtual void pad_56() {}  virtual void pad_57() {}  virtual void pad_58() {}  virtual void pad_59() {}
    virtual void pad_60() {}  virtual void pad_61() {}  virtual void pad_62() {}  virtual void pad_63() {}
    virtual void pad_64() {}  virtual void pad_65() {}  virtual void pad_66() {}  virtual void pad_67() {}
    virtual void pad_68() {}  virtual void pad_69() {}  virtual void pad_70() {}  virtual void pad_71() {}
    virtual void pad_72() {}  virtual void pad_73() {}  virtual void pad_74() {}  virtual void pad_75() {}
    virtual bool IsAutoCalc() { return false; }
    virtual void pad_77() {}  virtual void pad_78() {}  virtual void pad_79() {}  virtual void pad_80() {}
    virtual void pad_81() {}  virtual void pad_82() {}  virtual void pad_83() {}  virtual void pad_84() {}
    virtual void pad_85() {}  virtual void pad_86() {}  virtual void pad_87() {}  virtual void pad_88() {}
    virtual void pad_89() {}  virtual void pad_90() {}  virtual void pad_91() {}  virtual void pad_92() {}
    virtual void pad_93() {}  virtual void pad_94() {}  virtual void pad_95() {}  virtual void pad_96() {}
    virtual void pad_97() {}  virtual void pad_98() {}  virtual void pad_99() {}  virtual void pad_100() {}
    virtual void pad_101() {} virtual void pad_102() {}
    virtual int GetSpellType() { return 0; }

    char _pad0[0x90];                             // base classes up to listOfEffects
    BSTArrayHeapAllocator listOfEffects_alloc;    // 0x98
    BSTArrayBase listOfEffects_base;              // 0xA8: element count
    char _pad1[0x24];                             // 0xAC
    EnchantmentItemData data;                     // 0xD0
};

// EnchantmentItem::GetChargeTime // src: PDB 1.10.155
float __fastcall FUN_1400738e0(EnchantmentItem* a_this)
{
    const int kStaffEnchantment = 12;

    float fMaxChargeTime = 0.0f;

    if (a_this->GetSpellType() == kStaffEnchantment)
    {
        float fChargeTime = a_this->data.fChargeTime;
        if (a_this->IsAutoCalc())
        {
            for (unsigned int i = 0; i < a_this->listOfEffects_base.size; ++i)
            {
                EffectSetting* pEffectSetting =
                    ((EffectItem**)a_this->listOfEffects_alloc.data)[i]->pEffectSetting;
                if (!pEffectSetting->data.flags.ucNoChargeTime
                    && pEffectSetting->data.fSpellmakingChargeTime > fMaxChargeTime)
                {
                    fMaxChargeTime = pEffectSetting->data.fSpellmakingChargeTime;
                }
            }
            return fMaxChargeTime;
        }
        return fChargeTime;
    }
    return fMaxChargeTime;
}
}   // namespace f4m_1400738e0

// @f4 0x140073a60
namespace f4m_140073a60 {
struct Flags_73a60 { char pad[4]; uint8_t flag : 1; uint8_t rest : 7; };
struct S_73a60 { void* vt; char pad[0xd4]; uint32_t f_dc; };
extern "C" void FUN_140078da0(void*, uint32_t);
extern "C" float FUN_140665df0();
int32_t FUN_140073a60(S_73a60* self)
{
    void** vt = (void**)self->vt;
    void* r = ((void*(*)(void*))vt[0x400/8])(self);
    if (((Flags_73a60*)r)->flag)
        return self->f_dc;
    FUN_140078da0(self, 0);
    return (int)FUN_140665df0();
}
}   // namespace f4m_140073a60

// @f4 0x140073ab0
namespace f4m_140073ab0 {
class TESBoundObject;

// src: modding community (form header layout and form type)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType {
        kEnchantment = 0x18
    };

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class EnchantmentItem;

// src: PC_PDB_2019 (array specialization used for instance enchantments)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : entry(nullptr) {}
        explicit iterator(T* element) : entry(element) {}

        T& operator*() const { return *entry; }
        void operator++() { ++entry; }
        bool operator==(iterator right) const { return entry == right.entry; }
        uint32_t IndexFrom(T* first) const { return static_cast<uint32_t>(entry - first); }

    private:
        T* entry;
    };
};

// src: RTTI (refcount base)
struct BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: PC_PDB_2019 (class and base); enchantment methods named for their effects
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BSTArray<EnchantmentItem*>* GetEnchantments();
    virtual void ClearEnchantments();
    virtual void CreateEnchantments();
};

namespace BGSMod {
namespace Property {

// src: PC_PDB_2019 (layout); operation names follow their effects on enchantments
class Mod {
public:
    union DATATYPE {
        TESForm* form;
        uint64_t raw;
    };

    enum Operation {
        kSet,
        kRemove,
        kAdd
    };

    DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};

} // namespace Property
} // namespace BGSMod

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    kEnchantmentMemoryContext = 87
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore() const { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x140073ab0
class EnchantmentItem {
public:
    static void ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                const TESBoundObject* apObj, unsigned char acRank);
};

void EnchantmentItem::ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                      const TESBoundObject*, unsigned char)
{
    using BGSMod::Property::Mod;

    TESForm* form = arMod.Data.form;
    if (!form || form->formType != TESForm::kEnchantment)
        return;

    EnchantmentItem* enchantment = reinterpret_cast<EnchantmentItem*>(form);
    const AutoMemContext memoryContext(kEnchantmentMemoryContext);
    BSTArray<EnchantmentItem*>* enchantments = arData.GetEnchantments();
    if (!enchantments) {
        if (arMod.eOp == Mod::kRemove)
            goto restoreMemoryContext;

        arData.CreateEnchantments();
        enchantments = arData.GetEnchantments();
        if (!enchantments)
            goto restoreMemoryContext;
    }

    typedef BSTArray<EnchantmentItem*>::iterator Iterator;

    switch (static_cast<Mod::Operation>(arMod.eOp)) {
    case Mod::kSet:
        if (enchantments->data)
            enchantments->size = 0;
        // Fall through to append the replacement.
    case Mod::kAdd: {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(enchantments);
        const uint32_t index =
            enchantments->AddUninitialized(allocator, enchantments->capacity, sizeof(EnchantmentItem*));
        if (index != UINT32_MAX) {
            EnchantmentItem** entry = static_cast<EnchantmentItem**>(enchantments->data) + index;
            if (entry)
                new (entry) EnchantmentItem*(enchantment);
        }
        break;
    }
    case Mod::kRemove: {
        Iterator entry;
        if (enchantments->size)
            entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data));

        for (;;) {
            Iterator end;
            if (!enchantments->size)
                end = Iterator();
            else
                end = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + enchantments->size);

            if (entry == end)
                break;

            if (*entry == enchantment) {
                const uint32_t index = entry.IndexFrom(static_cast<EnchantmentItem**>(enchantments->data));
                if (enchantments->size == 1) {
                    if (enchantments->data)
                        enchantments->size = 0;
                } else {
                    enchantments->MoveItems(enchantments->data, index, index + 1, enchantments->size - index - 1, sizeof(EnchantmentItem*));
                    --enchantments->size;
                }
                if (!enchantments->size)
                    entry = Iterator();
                else
                    entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + index);
            } else {
                ++entry;
            }
        }
        break;
    }
    }

    if (!enchantments->size)
        arData.ClearEnchantments();

restoreMemoryContext:
    memoryContext.Restore();
}
}   // namespace f4m_140073ab0

// @f4 0x140073ca0
namespace f4m_140073ca0 {
void FUN_1400742e0(void*, void*);

struct SCA0 { char pad[0xd0]; int v; };

void FUN_140073CA0(SCA0* self, void* other)
{
    FUN_1400742e0(other, &self->v);
}
}   // namespace f4m_140073ca0

// @f4 0x140073cc0
namespace f4m_140073cc0 {
// Private stand-in (Q5 debt): a tagged record with a scattered field block.
struct TaggedRecord {
    char pad0000[0x1A];
    unsigned char tag;           // 0x1A
    char pad001B[0xB5];
    unsigned int fD0;            // 0xD0
    unsigned int fD4;            // 0xD4
    unsigned int fD8;            // 0xD8
    unsigned int fDC;            // 0xDC
    unsigned int fE0;            // 0xE0
    unsigned int fE4;            // 0xE4
    unsigned int fE8;            // 0xE8
    unsigned int pad0EC;
    unsigned long long fF0;      // 0xF0
    unsigned long long fF8;      // 0xF8
};

// Copies the record block when the tags agree; a missing source is tolerated.
void FUN_140073cc0(TaggedRecord* dst, const TaggedRecord* src)
{
    if (src == NULL) {
        return;
    }
    if (src->tag == dst->tag) {
        dst->fD0 = src->fD0;
        dst->fD4 = src->fD4;
        dst->fE4 = src->fE4;
        dst->fD8 = src->fD8;
        dst->fDC = src->fDC;
        dst->fE0 = src->fE0;
        dst->fE8 = src->fE8;
        dst->fF0 = src->fF0;
        dst->fF8 = src->fF8;
    }
}
}   // namespace f4m_140073cc0

// @f4 0x140073d50
namespace f4m_140073d50 {
struct EnchantmentData {
    int cost;
    unsigned flags;
    unsigned castType;
    int amount;
    unsigned targetType;
    unsigned enchantType;
    float chargeTime;
    unsigned __int64 baseEnchantment;
    unsigned __int64 wornRestrictions;
};

struct EnchantmentReader {
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* cursor;

    template<class T> void Read(T& field) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&field);
        for (unsigned i = 0; i < sizeof(T); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }
};

void FUN_140073d50(EnchantmentData* data, EnchantmentReader* reader)
{
    int cost = 0;
    unsigned flags = 0;
    unsigned baseEnchantment = 0;
    unsigned wornRestrictions = 0;
    reader->Read(cost);
    reader->Read(flags);
    reader->Read(data->castType);
    reader->Read(data->amount);
    reader->Read(data->targetType);
    reader->Read(data->enchantType);
    reader->Read(data->chargeTime);
    reader->Read(baseEnchantment);
    reader->Read(wornRestrictions);
    data->baseEnchantment = baseEnchantment;
    data->wornRestrictions = wornRestrictions;
    data->cost = cost;
    data->flags = flags;
}
}   // namespace f4m_140073d50

// @f4 0x140073fb0
namespace f4m_140073fb0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140073fb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140073fb0
