// src/f4staging/f4blk_141060000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>

// @f4 0x141067060
namespace f4m_141067060 {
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

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067060

// @f4 0x1410670c0
namespace f4m_1410670c0 {
struct Potion;

struct SummonPotionItem
{
    const void* vtable;
};

extern const void* DAT_142d61728[];
void FUN_14104ffe0(SummonPotionItem* item, Potion* potion, float score);

SummonPotionItem* FUN_1410670c0(SummonPotionItem* item, Potion* potion, float score)
{
    FUN_14104ffe0(item, potion, score);
    item->vtable = DAT_142d61728;
    return item;
}
}   // namespace f4m_1410670c0

// @f4 0x141067160
namespace f4m_141067160 {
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

class CombatMagicCasterTargetEffect;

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

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067160

// @f4 0x1410671c0
namespace f4m_1410671c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63228[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410671c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410671c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63228;
    return this;
}
}   // namespace f4m_1410671c0

// @f4 0x141067260
namespace f4m_141067260 {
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

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067260

// @f4 0x1410672c0
namespace f4m_1410672c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61128[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410672c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410672c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61128;
    return this;
}
}   // namespace f4m_1410672c0

// @f4 0x141067360
namespace f4m_141067360 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterArmor;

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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067360

// @f4 0x1410673c0
namespace f4m_1410673c0 {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>:
// builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x14104ffe0, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base_1410673c0 {
public:
    Base_1410673c0() { FUN_14104ffe0(); }
    virtual ~Base_1410673c0();

    void FUN_14104ffe0();  // the base part's constructor body
};

class CombatInventoryItemScroll;    // src: RTTI
class CombatMagicCasterArmor;  // src: RTTI

// src: RTTI (class and template arguments from the vtable's name)
template <class A, class B>
class CombatInventoryItemMagicT : public Base_1410673c0 {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class A, class B>
CombatInventoryItemMagicT<A, B>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT();
}   // namespace f4m_1410673c0

// @f4 0x1410673f0
namespace f4m_1410673f0 {
extern long DAT_145c08e70;
extern "C" void FUN_1402f7b50(void* obj, uint32_t a, uint32_t b);

extern void* DAT_142c4cc38[];
extern void* DAT_142d5c048[];
extern void* DAT_142d62fe8[];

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

MagicItem_141066ef0* FUN_1410673f0(MagicItem_141066ef0* self)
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
    (&self->vtable)[0] = DAT_142d62fe8;
    return self;
}
}   // namespace f4m_1410673f0

// @f4 0x141067460
namespace f4m_141067460 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067460

// @f4 0x1410674c0
namespace f4m_1410674c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62ce8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410674c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410674c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62ce8;
    return this;
}
}   // namespace f4m_1410674c0

// @f4 0x141067560
namespace f4m_141067560 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067560

// @f4 0x1410675c0
namespace f4m_1410675c0 {
struct SpellScroll;

struct ChameleonScrollItem
{
    const void* vtable;
};

extern const void* DAT_142d629e8[];
void FUN_14104ffe0(ChameleonScrollItem* item, SpellScroll* scroll, float score);

ChameleonScrollItem* FUN_1410675c0(ChameleonScrollItem* item, SpellScroll* scroll, float score)
{
    FUN_14104ffe0(item, scroll, score);
    item->vtable = DAT_142d629e8;
    return item;
}
}   // namespace f4m_1410675c0

// @f4 0x141067660
namespace f4m_141067660 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067660

// @f4 0x1410676c0
namespace f4m_1410676c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d620e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410676c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410676c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d620e8;
    return this;
}
}   // namespace f4m_1410676c0

// @f4 0x1410676f0
namespace f4m_1410676f0 {
struct ItemForm;
struct ItemInstanceData;

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct CloakTiming
{
    float elapsed;
    float remaining;

    CloakTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct CloakScrollItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;

    CloakTiming& GetCloakTiming()
    {
        const size_t cloakTimingOffset = 0x4c;
        return *reinterpret_cast<CloakTiming*>(reinterpret_cast<char*>(this) + cloakTimingOffset);
    }

    CloakScrollItem* FUN_1410676f0();
};

extern const void* DAT_142c4cc38[];
extern const void* DAT_142d5c048[];
extern const void* DAT_142d620e8[];
extern long DAT_145c08e70;
ObjectInstance* FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

CloakScrollItem* CloakScrollItem::FUN_1410676f0()
{
    dispatch = DAT_142c4cc38;
    references = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    dispatch = DAT_142d5c048;
    FUN_1402f7b50(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetCloakTiming().CloakTiming::CloakTiming();
    dispatch = DAT_142d620e8;
    return this;
}
}   // namespace f4m_1410676f0

// @f4 0x141067760
namespace f4m_141067760 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067760

// @f4 0x1410677c0
namespace f4m_1410677c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61de8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410677c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410677c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61de8;
    return this;
}
}   // namespace f4m_1410677c0

// @f4 0x141067860
namespace f4m_141067860 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067860

// @f4 0x1410678c0
namespace f4m_1410678c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d626e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410678c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410678c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d626e8;
    return this;
}
}   // namespace f4m_1410678c0

// @f4 0x141067960
namespace f4m_141067960 {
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

// src: RTTI (class name)
class CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterLight;

// src: RTTI (vtable ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@6B@)
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw();
    virtual ~CombatInventoryItemMagicT();
};

// Copy constructor of the light-caster scroll item.
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw()
    : CombatInventoryItemScroll(other)
{
}
}   // namespace f4m_141067960

// @f4 0x1410679c0
namespace f4m_1410679c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d623e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410679c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410679c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d623e8;
    return this;
}
}   // namespace f4m_1410679c0

// @f4 0x1410679f0
namespace f4m_1410679f0 {
// Default constructor of a CombatInventoryItemMagicT specialization (its RTTI
// vtable binds CombatInventoryItemScroll to CombatMagicCasterLight).  Only the
// offsets this constructor writes are modelled.  src: RTTI
#pragma pack(push, 4)
struct CombatInventoryItemMagic_ScrollLight
{
    void* volatile vtable;  // 0x00
    uint32_t refCount;      // 0x08
    unsigned char pad0c[4];
    void* field10;          // 0x10
    void* field18;          // 0x18
    uint32_t field20;       // 0x20
    uint32_t field24;       // 0x24
    void* field28;          // 0x28
    uint32_t field30;       // 0x30
    unsigned char pad34[0x18];
    void* volatile field4c; // 0x4c
};
#pragma pack(pop)

extern "C" void* DAT_142c4cc38[];  // src: RTTI - NiRefObject vtable
extern "C" void* DAT_142d5c048[];  // src: RTTI - CombatInventoryItem vtable
extern "C" void* DAT_142d623e8[];  // src: RTTI - CombatInventoryItemMagicT<Scroll, Light> vtable
extern long DAT_145c08e70;         // live reference-counted object counter
extern "C" void FUN_1402f7b50(void* object, void* first, void* second);

extern "C" void* FUN_1410679f0(CombatInventoryItemMagic_ScrollLight* self)
{
    self->vtable = DAT_142c4cc38;
    self->refCount = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    self->vtable = DAT_142d5c048;
    FUN_1402f7b50(&self->field10, 0, 0);
    self->field24 = 0;
    self->field28 = 0;
    self->field30 = 0;
    self->field4c = 0;
    self->vtable = DAT_142d623e8;
    return self;
}
}   // namespace f4m_1410679f0

// @f4 0x141067a60
namespace f4m_141067a60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067a60

// @f4 0x141067ac0
namespace f4m_141067ac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d60ee8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067ac0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067ac0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d60ee8;
    return this;
}
}   // namespace f4m_141067ac0

// @f4 0x141067b60
namespace f4m_141067b60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067b60

// @f4 0x141067bc0
namespace f4m_141067bc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d638e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067bc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067bc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d638e8;
    return this;
}
}   // namespace f4m_141067bc0

// @f4 0x141067c60
namespace f4m_141067c60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067c60

// @f4 0x141067cc0
namespace f4m_141067cc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d635e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067cc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067cc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d635e8;
    return this;
}
}   // namespace f4m_141067cc0

// @f4 0x141067d60
namespace f4m_141067d60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067d60

// @f4 0x141067dc0
namespace f4m_141067dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d614e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067dc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067dc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d614e8;
    return this;
}
}   // namespace f4m_141067dc0

// @f4 0x141067e60
namespace f4m_141067e60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067e60

// @f4 0x141067ec0
namespace f4m_141067ec0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63be8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067ec0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067ec0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63be8;
    return this;
}
}   // namespace f4m_141067ec0

// @f4 0x141067f60
namespace f4m_141067f60 {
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

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141067f60

// @f4 0x141067fc0
namespace f4m_141067fc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61ae8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141067fc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141067fc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61ae8;
    return this;
}
}   // namespace f4m_141067fc0
