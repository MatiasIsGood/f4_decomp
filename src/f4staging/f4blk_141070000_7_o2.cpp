// src/f4staging/f4blk_141070000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141077020
namespace f4m_141077020 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056960(BGSListForm* list, TESForm* form);

bool FUN_141077020(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056960(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077020

// @f4 0x141077070
namespace f4m_141077070 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058870(BGSListForm* list, TESForm* form);

bool FUN_141077070(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058870(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077070

// @f4 0x1410770c0
namespace f4m_1410770c0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055480(BGSListForm* list, TESForm* form);

bool FUN_1410770c0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055480(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410770c0

// @f4 0x141077110
namespace f4m_141077110 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410583c0(BGSListForm* list, TESForm* form);

bool FUN_141077110(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410583c0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077110

// @f4 0x141077160
namespace f4m_141077160 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058000(BGSListForm* list, TESForm* form);

bool FUN_141077160(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058000(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077160

// @f4 0x1410771b0
namespace f4m_1410771b0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057e20(BGSListForm* list, TESForm* form);

bool FUN_1410771b0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057e20(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410771b0

// @f4 0x141077200
namespace f4m_141077200 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057490(BGSListForm* list, TESForm* form);

bool FUN_141077200(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057490(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077200

// @f4 0x141077250
namespace f4m_141077250 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141056f10(BGSListForm* list, TESForm* form);

bool FUN_141077250(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141056f10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077250

// @f4 0x1410772a0
namespace f4m_1410772a0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141057c00(BGSListForm* list, TESForm* form);

bool FUN_1410772a0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141057c00(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410772a0

// @f4 0x1410772f0
namespace f4m_1410772f0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_1410579d0(BGSListForm* list, TESForm* form);

bool FUN_1410772f0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_1410579d0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410772f0

// @f4 0x141077340
namespace f4m_141077340 {
class CheckSubject;
bool FUN_141050090(void* owner, CheckSubject* subject);   // the first check
bool FUN_14089e260(CheckSubject* subject);                // the check that must fail

// src: the function's name is not known. True when FUN_141050090 passes and FUN_14089e260 fails for the subject.
bool FUN_141077340(void* owner, CheckSubject* subject)
{
    return FUN_141050090(owner, subject) && !FUN_14089e260(subject);
}
}   // namespace f4m_141077340

// @f4 0x141077370
namespace f4m_141077370 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059650(BGSListForm* list, TESForm* form);

bool FUN_141077370(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059650(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077370

// @f4 0x1410773c0
namespace f4m_1410773c0 {
struct CombatActor;

// Staff item that casts a reanimate spell in combat.
struct CombatReanimateStaffItem
{
    bool FUN_1410773c0(CombatActor* actor);
};

bool FUN_141050090(CombatReanimateStaffItem* item, CombatActor* actor);
bool FUN_141058cb0(CombatActor* actor, CombatReanimateStaffItem* item);

// The item is usable when the base staff checks pass and the reanimate caster accepts the actor.
bool CombatReanimateStaffItem::FUN_1410773c0(CombatActor* actor)
{
    return FUN_141050090(this, actor) && FUN_141058cb0(actor, this);
}
}   // namespace f4m_1410773c0

// @f4 0x141077410
namespace f4m_141077410 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055ed0(BGSListForm* list, TESForm* form);

bool FUN_141077410(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055ed0(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077410

// @f4 0x141077460
namespace f4m_141077460 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141059a10(BGSListForm* list, TESForm* form);

bool FUN_141077460(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141059a10(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077460

// @f4 0x1410774b0
namespace f4m_1410774b0 {
// FUN_1410774b0: a check on an actor: true when FUN_141050090 accepts it, FUN_14089e260 does not, and the timer
// FUN_1409baf30 finds for it (under the key in DAT_145ad7b10) has run its length by the time in DAT_145ac7a08. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float DAT_145ac7a08;        // the current time
extern TimerKey DAT_145ad7b10;     // the timer's key

struct CheckedActor
{
    uint8_t unknown000[0x58];
    TimerHolder* timers;
};

bool FUN_14089e260(CheckedActor* actor);
const TimerSpan* FUN_1409baf30(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool FUN_1410774b0(CheckedActor* actor);
    bool FUN_141050090(CheckedActor* actor);
};

bool ActorCheck::FUN_1410774b0(CheckedActor* actor)
{
    if (FUN_141050090(actor) && !FUN_14089e260(actor))
    {
        TimerSpan scratch;
        const TimerSpan* timer = FUN_1409baf30(actor->timers, &scratch, &DAT_145ad7b10);
        if (DAT_145ac7a08 - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace f4m_1410774b0

// @f4 0x141077510
namespace f4m_141077510 {
struct UnkFilterTarget;

bool FUN_141050090(UnkFilterTarget* first, UnkFilterTarget* second);
bool FUN_141056960(UnkFilterTarget* second, UnkFilterTarget* first);

// Whether the target passes both of the checks the caller asks about.
bool FUN_141077510(UnkFilterTarget* first, UnkFilterTarget* second)
{
    return FUN_141050090(first, second) && FUN_141056960(second, first);
}
}   // namespace f4m_141077510

// @f4 0x141077560
namespace f4m_141077560 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141058870(BGSListForm* list, TESForm* form);

bool FUN_141077560(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141058870(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141077560

// @f4 0x1410775b0
namespace f4m_1410775b0 {
struct TESForm;
struct BGSListForm;

bool FUN_141050090(TESForm* form, BGSListForm* list);
bool FUN_141055480(BGSListForm* list, TESForm* form);

bool FUN_1410775b0(TESForm* form, BGSListForm* list)
{
    if (FUN_141050090(form, list)) {
        if (FUN_141055480(list, form)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410775b0

// @f4 0x141077600
namespace f4m_141077600 {
unsigned char FUN_14089e260();

bool FUN_141077600()
{
    unsigned char result = FUN_14089e260();
    return result == 0;
}
}   // namespace f4m_141077600

// @f4 0x141077620
namespace f4m_141077620 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is FUN_14104da80.
class CombatInventoryItem_FUN_14104da80
{
public:
    CombatInventoryItem_FUN_14104da80(const CombatInventoryItem_FUN_14104da80& other) throw();
    virtual ~CombatInventoryItem_FUN_14104da80();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x38 - 0x8];
};

struct CombatMagicPair_141077620
{
    uint32_t first;
    uint32_t second;
};

// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class CombatInventoryItemMagic : public CombatInventoryItem_FUN_14104da80
{
public:
    virtual ~CombatInventoryItemMagic();

    void* spell;                    // 0x38
    uint32_t value40;               // 0x40
    uint32_t value44;               // 0x44
    uint32_t value48;               // 0x48
    CombatMagicPair_141077620 pair; // 0x4C
};

class CombatMagicCasterArmor;

// src: RTTI (vtable ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@6B@)
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw() : Item(other) {}
    virtual ~CombatInventoryItemMagicT();

    CombatInventoryItem_FUN_14104da80* Clone() const;
};

// Clone (virtual slot 10): a copy of this armor-caster magic item.
template <>
CombatInventoryItem_FUN_14104da80* CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::Clone() const
{
    return new CombatInventoryItemMagicT(*this);
}
}   // namespace f4m_141077620

// @f4 0x1410776d0
namespace f4m_1410776d0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62aa8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410776d0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62aa8;
        return object;
    }
    return 0;
}
}   // namespace f4m_1410776d0

// @f4 0x141077780
namespace f4m_141077780 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(void*, void*);
extern void* FUN_141b0efd0(void*, long, long, long);
extern void FUN_14104da80(void*, const void*);

class CombatInventoryItemMagic;
class CombatMagicCasterChameleon;

// Two dwords at +0x4c read and written as one 64-bit value; 4-byte alignment keeps it at 0x4c.
struct Pair_141077780 {
    uint32_t lo;
    uint32_t hi;
};

// The base item this clone copies into a fresh allocation (Q5 flagged until include/ has it); src: RTTI.
class CombatInventoryItemMagic {
public:
    __forceinline CombatInventoryItemMagic(const CombatInventoryItemMagic* src) throw() {
        f38 = src->f38;
        f40 = src->f40;
        f44 = src->f44;
        f48 = src->f48;
        f4c = src->f4c;
    }
    virtual void Placeholder();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint64_t f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    Pair_141077780 f4c;
};

// The concrete template specialization of this item (Q5 flagged until include/ has it); src: RTTI.
template <class A, class B>
class CombatInventoryItemMagicT : public CombatInventoryItemMagic {
public:
    __forceinline CombatInventoryItemMagicT(const CombatInventoryItemMagicT* src) throw()
        : CombatInventoryItemMagic(src) {}
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon> Item_141077780;

// Clones this item into a freshly allocated instance, or 0 when the allocator returns none.
Item_141077780* FUN_141077780(Item_141077780* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Item_141077780* p = (Item_141077780*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, 0);
    if (p) {
        FUN_14104da80(p, self);
        new (p) Item_141077780(self);
        return p;
    }
    return 0;
}
}   // namespace f4m_141077780

// @f4 0x141077830
namespace f4m_141077830 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61ea8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077830(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61ea8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077830

// @f4 0x1410778e0
namespace f4m_1410778e0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61ba8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410778e0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61ba8;
        return object;
    }
    return 0;
}
}   // namespace f4m_1410778e0

// @f4 0x141077990
namespace f4m_141077990 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d624a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077990(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d624a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077990

// @f4 0x141077a40
namespace f4m_141077a40 {
// DAT_1438cce00 is the one-time-init state of the global allocator (0 uninit, 1 busy, 2 ready);
// DAT_1438cc980 is the allocator itself.  The two vtable names come from the executable's RTTI.
extern "C" {
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void* allocator, void* state);
void* FUN_141b0efd0(void* allocator, uint32_t size, uint32_t arg3, uint32_t arg4);
void FUN_14104da80(void* dest, const void* src);
}

class CombatMagicCasterLight {
public:
    virtual void lightVirtual();
};

class CombatInventoryItemMagic {
public:
    virtual void magicVirtual();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t f4cLo;
    uint32_t f4cHi;
};

template <class Item, class Caster>
class CombatInventoryItemMagicT {
public:
    virtual void templatedVirtual();
};

// Virtual clone (slot 10) of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>.
// src: RTTI (owner of virtual slot 10) and the allocator/helper symbols in the executable.
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* FUN_141077a40(CombatInventoryItemMagic* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, 0);
    if (mem) {
        FUN_14104da80(mem, self);

        CombatInventoryItemMagic* mid = new (mem) CombatInventoryItemMagic;
        mid->f38 = self->f38;
        mid->f40 = self->f40;
        mid->f44 = self->f44;
        mid->f48 = self->f48;
        *(uint64_t*)&mid->f4cLo = *(uint64_t*)&self->f4cLo;

        return new (mem) CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>;
    }
    return 0;
}
}   // namespace f4m_141077a40

// @f4 0x141077af0
namespace f4m_141077af0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d60ca8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077af0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d60ca8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077af0

// @f4 0x141077ba0
namespace f4m_141077ba0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d636a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077ba0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d636a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077ba0

// @f4 0x141077c50
namespace f4m_141077c50 {
extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* object, void* guard);
    void* FUN_141b0efd0(void* pool, uint32_t size, uint32_t a3, uint32_t a4);
    void FUN_14104da80(void* dest, const void* source);
}

// src: RTTI
class CombatInventoryItemMagic {
public:
    virtual void itemVirtual();
    void* itemField08;
    void* itemField10;
    void* itemField18;
    void* itemField20;
    void* itemField28;
    void* itemField30;
};

// src: RTTI
class CombatMagicCasterReanimate {
public:
    void* casterTarget;
    uint32_t casterCount;
    uint32_t casterFlags;
    uint32_t casterIndex;
    uint32_t casterLow;
    uint32_t casterHigh;
};

// src: RTTI
template<class T, class U>
class CombatInventoryItemMagicT {
public:
    virtual void itemVirtual();
    void* itemField08;
    void* itemField10;
    void* itemField18;
    void* itemField20;
    void* itemField28;
    void* itemField30;
    U caster;
};

inline void* operator new(size_t, void* address) { return address; }

// src: RTTI (virtual function slot 10 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>)
void* FUN_141077c50(CombatInventoryItemMagic* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* allocation = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, 0);
    if (allocation) {
        FUN_14104da80(allocation, self);
        new (allocation) CombatInventoryItemMagic();

        CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* dst =
            reinterpret_cast<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>*>(allocation);
        const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* src =
            reinterpret_cast<const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>*>(self);
        dst->caster.casterTarget = src->caster.casterTarget;
        dst->caster.casterCount = src->caster.casterCount;
        dst->caster.casterFlags = src->caster.casterFlags;
        dst->caster.casterIndex = src->caster.casterIndex;
        *reinterpret_cast<uint64_t*>(&dst->caster.casterLow) =
            *reinterpret_cast<const uint64_t*>(&src->caster.casterLow);

        new (allocation) CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>();
        return allocation;
    }
    return nullptr;
}
}   // namespace f4m_141077c50

// @f4 0x141077d00
namespace f4m_141077d00 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d612a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077d00(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d612a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077d00

// @f4 0x141077db0
namespace f4m_141077db0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d639a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077db0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d639a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077db0

// @f4 0x141077e60
namespace f4m_141077e60 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d618a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077e60(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d618a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077e60

// @f4 0x141077f10
namespace f4m_141077f10 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d615a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077f10(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d615a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077f10

// @f4 0x141077fc0
namespace f4m_141077fc0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d630a8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141077fc0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d630a8;
        return object;
    }
    return 0;
}
}   // namespace f4m_141077fc0
