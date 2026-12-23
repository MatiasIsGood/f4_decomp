// src/f4staging/f4blk_141060000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include <float.h>

// @f4 0x141069060
namespace f4m_141069060 {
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

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141069060

// @f4 0x1410690c0
namespace f4m_1410690c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61668[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410690c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410690c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61668;
    return this;
}
}   // namespace f4m_1410690c0

// @f4 0x141069160
namespace f4m_141069160 {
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

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141069160

// @f4 0x1410691c0
namespace f4m_1410691c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63168[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410691c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410691c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63168;
    return this;
}
}   // namespace f4m_1410691c0

// @f4 0x141069260
namespace f4m_141069260 {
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

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141069260

// @f4 0x1410692c0
namespace f4m_1410692c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61068[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410692c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410692c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61068;
    return this;
}
}   // namespace f4m_1410692c0

// @f4 0x1410693d0
namespace f4m_1410693d0 {
struct Object;
struct Arg1;

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
};
#pragma pack(pop)

extern void* DAT_142d5c768[];
void FUN_14104da80();

Object* FUN_1410693d0(Object* apThis, Arg1* apArg1)
{
	FUN_14104da80();
	apThis->pVtable = DAT_142d5c768;
	apThis->u38 = apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = apArg1->u48;
	apThis->u4c = apArg1->u4c;
	return apThis;
}
}   // namespace f4m_1410693d0

// @f4 0x141069490
namespace f4m_141069490 {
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

// src: RTTI (??_7CombatInventoryItemPotion@@6B@)
class CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemPotion(const CombatInventoryItemPotion& other);
    virtual ~CombatInventoryItemPotion();
};

CombatInventoryItemPotion::CombatInventoryItemPotion(const CombatInventoryItemPotion& other) :
    CombatInventoryItemMagic(other)
{
}
}   // namespace f4m_141069490

// @f4 0x1410694f0
namespace f4m_1410694f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d5cdc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410694f0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410694f0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d5cdc8;
    return this;
}
}   // namespace f4m_1410694f0

// @f4 0x141069520
namespace f4m_141069520 {
struct ItemForm;
struct ItemInstanceData;

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct PotionTiming
{
    float elapsed;
    float remaining;

    PotionTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct CombatInventoryItemPotion
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;

    PotionTiming& GetPotionTiming()
    {
        const size_t potionTimingOffset = 0x4c;
        return *reinterpret_cast<PotionTiming*>(reinterpret_cast<char*>(this) + potionTimingOffset);
    }

    CombatInventoryItemPotion* FUN_141069520();
};

extern const void* DAT_142c4cc38[];
extern const void* DAT_142d5c048[];
extern const void* DAT_142d5cdc8[];
extern long DAT_145c08e70;
ObjectInstance* FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

CombatInventoryItemPotion* CombatInventoryItemPotion::FUN_141069520()
{
    dispatch = DAT_142c4cc38;
    references = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    dispatch = DAT_142d5c048;
    FUN_1402f7b50(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetPotionTiming().PotionTiming::PotionTiming();
    dispatch = DAT_142d5cdc8;
    return this;
}
}   // namespace f4m_141069520

// @f4 0x141069590
namespace f4m_141069590 {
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

// src: RTTI (??_7CombatInventoryItemScroll@@6B@)
class CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemScroll(const CombatInventoryItemScroll& other);
    virtual ~CombatInventoryItemScroll();
};

CombatInventoryItemScroll::CombatInventoryItemScroll(const CombatInventoryItemScroll& other) :
    CombatInventoryItemMagic(other)
{
}
}   // namespace f4m_141069590

// @f4 0x1410695f0
namespace f4m_1410695f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d5cea8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410695f0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410695f0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d5cea8;
    return this;
}
}   // namespace f4m_1410695f0

// @f4 0x141069690
namespace f4m_141069690 {
// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is FUN_14104da80.
class CombatInventoryItem_FUN_14104da80
{
public:
    CombatInventoryItem_FUN_14104da80(const CombatInventoryItem_FUN_14104da80& other);
    virtual ~CombatInventoryItem_FUN_14104da80();

    char pad08[0x38 - 0x8];
};

struct CombatMagicPair_141069690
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
    CombatMagicPair_141069690 pair; // 0x4C
};

// src: RTTI (vtable ??_7CombatInventoryItemStaff@@6B@)
class CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemStaff(const CombatInventoryItemStaff& other);
    virtual ~CombatInventoryItemStaff();
};

CombatInventoryItemStaff::CombatInventoryItemStaff(const CombatInventoryItemStaff& other) : CombatInventoryItemMagic(other)
{
}
}   // namespace f4m_141069690

// @f4 0x1410696f0
namespace f4m_1410696f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d5cce8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410696f0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410696f0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d5cce8;
    return this;
}
}   // namespace f4m_1410696f0

// @f4 0x141069a00
namespace f4m_141069a00 {
struct CombatInventoryItem;
struct CombatInventoryItemDispatch
{
    void (*itemMethods[22])();
    const void* (*getMagicItem)(CombatInventoryItem*);
};

struct CombatInventoryItem
{
    const CombatInventoryItemDispatch* dispatch;
    volatile long references;
};

struct InventoryItemReference
{
    CombatInventoryItem* item;

    explicit InventoryItemReference(CombatInventoryItem* value) : item(value)
    {
        if (value)
            _InterlockedIncrement(&value->references);
    }
};

struct CombatMagicCasterDisarm
{
    const void* dispatch;
    long references;
    InventoryItemReference inventoryItem;
    const void* magicItem;
};

extern long DAT_145c08e70;
extern const void* DAT_142c4cc38[];
extern const void* DAT_142d5cfb8[];
extern const void* DAT_142d5d338[];

CombatMagicCasterDisarm* FUN_141069a00(CombatMagicCasterDisarm* caster, CombatInventoryItem* item)
{
    caster->dispatch = DAT_142c4cc38;
    caster->references = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    caster->dispatch = DAT_142d5cfb8;
    caster->inventoryItem.InventoryItemReference::InventoryItemReference(item);
    CombatInventoryItem* inventoryItem = caster->inventoryItem.item;
    caster->magicItem = inventoryItem->dispatch->getMagicItem(inventoryItem);
    caster->dispatch = DAT_142d5d338;
    return caster;
}
}   // namespace f4m_141069a00

// @f4 0x141069bb0
namespace f4m_141069bb0 {
struct CombatItem;
struct MagicEffect;
typedef MagicEffect* (*GetEffectMethod)(CombatItem* item);

struct CombatItem
{
    const GetEffectMethod* dispatch;
    long references;

    MagicEffect* GetEffect() { return dispatch[22](this); }
};

struct CombatMagicCasterOffensive
{
    const void* dispatch;
    long references;

    struct CasterInput {
        CombatItem* item;
        MagicEffect* effect;

        void Initialize(CombatItem* source)
        {
            item = source;
            if (source) {
                _InterlockedIncrement(&source->references);
            }
            effect = item->GetEffect();
        }
    } input;

    struct CastTimes {
        float lastEvaluationTime;
        float lastCastTime;
        float lastTargetTime;
        float lastUpdateTime;

        void Reset()
        {
            lastEvaluationTime = -FLT_MAX;
            lastCastTime = -FLT_MAX;
            lastTargetTime = -FLT_MAX;
            lastUpdateTime = -FLT_MAX;
        }
    } times;
};

extern const void* DAT_142c4cc38[];
extern const void* DAT_142d5cfb8[];
extern const void* DAT_142d5d038[];
extern long DAT_145c08e70;

CombatMagicCasterOffensive* FUN_141069bb0(CombatMagicCasterOffensive* caster, CombatItem* item)
{
    caster->references = 0;
    caster->dispatch = DAT_142c4cc38;
    _InterlockedIncrement(&DAT_145c08e70);
    caster->dispatch = DAT_142d5cfb8;
    caster->input.Initialize(item);
    caster->dispatch = DAT_142d5d038;
    caster->times.Reset();
    return caster;
}
}   // namespace f4m_141069bb0

// @f4 0x141069f80
namespace f4m_141069f80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
    void* m18; // +0x18
    unsigned int m20; // +0x20
    unsigned int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(Object2*);
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d0d8[];

void* FUN_141069f80(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d5cfb8;
    (&apArg1->m10)[0] = (Object3*)apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    apArg1->m18 = apArg1->m10->vf22(apArg2);
    apArg1->m0 = DAT_142d5d0d8;
    (&apArg1->m20)[0] = 0xff7fffff;
    apArg1->m24 = 0xff7fffff;
    return apArg1;
}
}   // namespace f4m_141069f80
