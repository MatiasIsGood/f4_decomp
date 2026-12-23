// src/f4staging/f4blk_141060000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141066060
namespace f4m_141066060 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066060

// @f4 0x1410660c0
namespace f4m_1410660c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d615a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410660c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410660c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d615a8;
    return this;
}
}   // namespace f4m_1410660c0

// @f4 0x141066160
namespace f4m_141066160 {
// Two-phase vtable via the DAT address form (claim 155/178/192 rule).
extern char DAT_142d5c768;      // ??_7CombatInventoryItemMagic@@6B@
extern char DAT_142d630a8;      // ??_7?$CombatInventoryItemMagicT@...TargetEffect@@@@6B@

extern void FUN_14104da80(void*, void*);

// Source of the five-field tail copy: same pack(4) layout as the target.
#pragma pack(push, 4)
struct Src194 {
    char pad1[0x38];        // Q4 debt (0x00-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)
};

// Stand-in (Q5 flagged until include/ has the class): explicit vtbl member,
// manual stores because FUN_141066160 is not a name-matched ctor (claim 174).
struct Cls141066160 {
    void* vtbl;             // +0x00 (VT1, then overwritten with VT2)
    char pad1[0x30];        // Q4 debt (0x08-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)

    Cls141066160* FUN_141066160(Src194* src);
};
#pragma pack(pop)

Cls141066160* Cls141066160::FUN_141066160(Src194* src)
{
    FUN_14104da80(this, src);
    vtbl = &DAT_142d5c768;
    f38 = src->f38;
    f40 = src->f40;
    f44 = src->f44;
    f48 = src->f48;
    f4c = src->f4c;
    vtbl = &DAT_142d630a8;
    return this;
}
}   // namespace f4m_141066160

// @f4 0x1410661c0
namespace f4m_1410661c0 {
extern "C" void FUN_14104ffe0(void* a1);

class CombatInventoryItemMagic {};
class CombatMagicCasterTargetEffect {};

template<class A, class B>
class CombatInventoryItemMagicT {
public:
    CombatInventoryItemMagicT() {}
    virtual void FUN_vtable_anchor() {}
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect> ItemT;

ItemT* FUN_1410661c0(ItemT* self)
{
    FUN_14104ffe0(self);
    self->CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT();
    return self;
}
}   // namespace f4m_1410661c0

// @f4 0x141066260
namespace f4m_141066260 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066260

// @f4 0x1410662c0
namespace f4m_1410662c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d60fa8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410662c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410662c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d60fa8;
    return this;
}
}   // namespace f4m_1410662c0

// @f4 0x1410662f0
namespace f4m_1410662f0 {
struct ItemForm;
struct ItemInstanceData;

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct CastTiming
{
    float elapsed;
    float remaining;

    CastTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(0), state(0) {}
};

struct WardInventoryItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;
    uint8_t magicItemState[0x14];
    CastTiming timing;

    WardInventoryItem* FUN_1410662f0();
};

extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5c048[];
extern const void* const DAT_142d60fa8[];
extern long DAT_145c08e70;

ObjectInstance* FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

WardInventoryItem* WardInventoryItem::FUN_1410662f0()
{
    dispatch = DAT_142c4cc38;
    references = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    dispatch = DAT_142d5c048;
    FUN_1402f7b50(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    timing.CastTiming::CastTiming();
    dispatch = DAT_142d60fa8;
    return this;
}
}   // namespace f4m_1410662f0

// @f4 0x141066360
namespace f4m_141066360 {
struct MagicItem;
struct InventoryRecord;
struct InventoryExtraData;

struct CombatInventoryItem
{
    const void* vtable;
    int32_t references;
    InventoryRecord* item;
    InventoryExtraData* extraData;
    uint32_t count;
    uint32_t flags;
    void* equippedInstance;
    uint64_t instanceState;
};

struct MagicUseState
{
    uint32_t flags;
    uint32_t useCount;
};

struct CombatInventoryItemMagic
{
    CombatInventoryItem inventoryItem;
    MagicItem* magic;
    uint32_t category;
    uint32_t castingState;
    uint32_t effectState;
    MagicUseState use;
};

extern const void* DAT_142d5c768[];
extern const void* DAT_142d62f28[];
CombatInventoryItem* FUN_14104da80(CombatInventoryItem* item, const CombatInventoryItem* source);

CombatInventoryItemMagic* FUN_141066360(CombatInventoryItemMagic* item, const CombatInventoryItemMagic* source)
{
    FUN_14104da80(&item->inventoryItem, &source->inventoryItem);
    item->inventoryItem.vtable = DAT_142d5c768;
    item->magic = source->magic;
    item->category = source->category;
    item->castingState = source->castingState;
    item->effectState = source->effectState;
    item->use = source->use;
    item->inventoryItem.vtable = DAT_142d62f28;
    return item;
}
}   // namespace f4m_141066360

// @f4 0x1410663c0
namespace f4m_1410663c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62f28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410663c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410663c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62f28;
    return this;
}
}   // namespace f4m_1410663c0

// @f4 0x141066460
namespace f4m_141066460 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066460

// @f4 0x1410664c0
namespace f4m_1410664c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62c28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410664c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410664c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62c28;
    return this;
}
}   // namespace f4m_1410664c0

// @f4 0x141066560
namespace f4m_141066560 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066560

// @f4 0x1410665c0
namespace f4m_1410665c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62928[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410665c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410665c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62928;
    return this;
}
}   // namespace f4m_1410665c0

// @f4 0x141066660
namespace f4m_141066660 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066660

// @f4 0x1410666c0
namespace f4m_1410666c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62028[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410666c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410666c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62028;
    return this;
}
}   // namespace f4m_1410666c0

// @f4 0x141066760
namespace f4m_141066760 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066760

// @f4 0x1410667c0
namespace f4m_1410667c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61d28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410667c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410667c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61d28;
    return this;
}
}   // namespace f4m_1410667c0

// @f4 0x141066860
namespace f4m_141066860 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066860

// @f4 0x1410668c0
namespace f4m_1410668c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410668c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410668c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62628;
    return this;
}
}   // namespace f4m_1410668c0

// @f4 0x141066960
namespace f4m_141066960 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066960

// @f4 0x1410669c0
namespace f4m_1410669c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62328[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410669c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410669c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62328;
    return this;
}
}   // namespace f4m_1410669c0

// @f4 0x141066a60
namespace f4m_141066a60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066a60

// @f4 0x141066ac0
namespace f4m_141066ac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d60e28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066ac0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066ac0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d60e28;
    return this;
}
}   // namespace f4m_141066ac0

// @f4 0x141066b60
namespace f4m_141066b60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066b60

// @f4 0x141066bc0
namespace f4m_141066bc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63828[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066bc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066bc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63828;
    return this;
}
}   // namespace f4m_141066bc0

// @f4 0x141066c60
namespace f4m_141066c60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066c60

// @f4 0x141066cc0
namespace f4m_141066cc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63528[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066cc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066cc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63528;
    return this;
}
}   // namespace f4m_141066cc0

// @f4 0x141066d60
namespace f4m_141066d60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066d60

// @f4 0x141066dc0
namespace f4m_141066dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61428[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066dc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066dc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61428;
    return this;
}
}   // namespace f4m_141066dc0

// @f4 0x141066e60
namespace f4m_141066e60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066e60

// @f4 0x141066ec0
namespace f4m_141066ec0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63b28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066ec0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066ec0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63b28;
    return this;
}
}   // namespace f4m_141066ec0

// @f4 0x141066ef0
namespace f4m_141066ef0 {
extern long DAT_145c08e70;
extern "C" void FUN_1402f7b50(void* obj, uint32_t a, uint32_t b);

extern void* DAT_142c4cc38[];
extern void* DAT_142d5c048[];
extern void* DAT_142d63b28[];

struct MagicItem_141066ef0 {
    void** vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
};

MagicItem_141066ef0* FUN_141066ef0(MagicItem_141066ef0* self)
{
    self->vtable = DAT_142c4cc38;
    self->refCount = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    self->vtable = DAT_142d5c048;
    FUN_1402f7b50(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    (&self->unk4c)[0] = 0;
    self->unk50 = 0;
    (&self->vtable)[0] = DAT_142d63b28;
    return self;
}
}   // namespace f4m_141066ef0

// @f4 0x141066f60
namespace f4m_141066f60 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void FUN_14104da80(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { FUN_14104da80(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141066f60

// @f4 0x141066fc0
namespace f4m_141066fc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61a28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141066fc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141066fc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61a28;
    return this;
}
}   // namespace f4m_141066fc0
