// src/f4staging/f4blk_141060000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include <atomic>

// @f4 0x141068060
namespace f4m_141068060 {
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068060

// @f4 0x1410680c0
namespace f4m_1410680c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d617e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410680c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410680c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d617e8;
    return this;
}
}   // namespace f4m_1410680c0

// @f4 0x141068160
namespace f4m_141068160 {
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

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068160

// @f4 0x1410681c0
namespace f4m_1410681c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d632e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410681c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410681c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d632e8;
    return this;
}
}   // namespace f4m_1410681c0

// @f4 0x141068260
namespace f4m_141068260 {
struct MagicItem;

extern const void* DAT_142d5c768;
extern const void* DAT_142d611e8;

struct MagicItemParameters
{
    uint32_t targetFlags;
    uint32_t castFlags;
};

struct MagicItem
{
    const void* dispatch;
    unsigned char inventoryState[0x30];
    void* spell;
    uint32_t castingType;
    uint32_t deliveryType;
    uint32_t cost;
    MagicItemParameters parameters;
};

void FUN_14104da80(MagicItem* item, const MagicItem* source);

MagicItem* FUN_141068260(MagicItem* item, const MagicItem* source)
{
    FUN_14104da80(item, source);
    item->dispatch = &DAT_142d5c768;
    item->spell = source->spell;
    item->castingType = source->castingType;
    item->deliveryType = source->deliveryType;
    item->cost = source->cost;
    item->parameters = source->parameters;
    item->dispatch = &DAT_142d611e8;
    return item;
}
}   // namespace f4m_141068260

// @f4 0x1410682c0
namespace f4m_1410682c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d611e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410682c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410682c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d611e8;
    return this;
}
}   // namespace f4m_1410682c0

// @f4 0x141068360
namespace f4m_141068360 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068360

// @f4 0x1410683c0
namespace f4m_1410683c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62e68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410683c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410683c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62e68;
    return this;
}
}   // namespace f4m_1410683c0

// @f4 0x141068460
namespace f4m_141068460 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068460

// @f4 0x1410684c0
namespace f4m_1410684c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62b68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410684c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410684c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62b68;
    return this;
}
}   // namespace f4m_1410684c0

// @f4 0x141068560
namespace f4m_141068560 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068560

// @f4 0x1410685c0
namespace f4m_1410685c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62868[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410685c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410685c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62868;
    return this;
}
}   // namespace f4m_1410685c0

// @f4 0x141068660
namespace f4m_141068660 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068660

// @f4 0x1410686c0
namespace f4m_1410686c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61f68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410686c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410686c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61f68;
    return this;
}
}   // namespace f4m_1410686c0

// @f4 0x141068760
namespace f4m_141068760 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068760

// @f4 0x1410687c0
namespace f4m_1410687c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61c68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410687c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410687c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61c68;
    return this;
}
}   // namespace f4m_1410687c0

// @f4 0x141068860
namespace f4m_141068860 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068860

// @f4 0x1410688c0
namespace f4m_1410688c0 {
struct StaffForm;
struct InvisibilityStaffItem
{
    const void* const* dispatch;

    InvisibilityStaffItem* FUN_1410688c0(StaffForm* form, float score);
};

extern const void* const DAT_142d62568[];
InvisibilityStaffItem* FUN_14104ffe0(InvisibilityStaffItem* item, StaffForm* form, float score);

InvisibilityStaffItem* InvisibilityStaffItem::FUN_1410688c0(StaffForm* form, float score)
{
    FUN_14104ffe0(this, form, score);
    dispatch = DAT_142d62568;
    return this;
}
}   // namespace f4m_1410688c0

// @f4 0x141068960
namespace f4m_141068960 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068960

// @f4 0x1410689c0
namespace f4m_1410689c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d62268[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410689c0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410689c0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d62268;
    return this;
}
}   // namespace f4m_1410689c0

// @f4 0x141068a60
namespace f4m_141068a60 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068a60

// @f4 0x141068ac0
namespace f4m_141068ac0 {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>:
// builds the staff base, then sets this class's vtable.  src: RTTI (the vtable it stores)

// A staff in an actor's combat inventory.  src: RTTI
// Its out-of-line default constructor (0x14104ffe0, which also sets the staff vtable) has no bound name yet,
// so the constructor here only forwards to it.
class __declspec(novtable) CombatInventoryItemStaff {
public:
    CombatInventoryItemStaff() { FUN_14104ffe0(); }
    virtual ~CombatInventoryItemStaff();

    void FUN_14104ffe0();  // the staff's default constructor body
};

class CombatMagicCasterOffensive;  // src: RTTI

// A magic combat item that casts through Caster.  src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>::CombatInventoryItemMagicT();
}   // namespace f4m_141068ac0

// @f4 0x141068af0
namespace f4m_141068af0 {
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

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct OffensiveStaffItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;

    CastTiming& GetCastTiming()
    {
        const size_t castTimingOffset = 0x4c;
        return *reinterpret_cast<CastTiming*>(reinterpret_cast<char*>(this) + castTimingOffset);
    }

    OffensiveStaffItem* FUN_141068af0();
};

extern const void* DAT_142c4cc38[];
extern const void* DAT_142d5c048[];
extern const void* DAT_142d60d68[];
extern long DAT_145c08e70;
ObjectInstance* FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

OffensiveStaffItem* OffensiveStaffItem::FUN_141068af0()
{
    dispatch = DAT_142c4cc38;
    references = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    dispatch = DAT_142d5c048;
    FUN_1402f7b50(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetCastTiming().CastTiming::CastTiming();
    dispatch = DAT_142d60d68;
    return this;
}
}   // namespace f4m_141068af0

// @f4 0x141068b60
namespace f4m_141068b60 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068b60

// @f4 0x141068bc0
namespace f4m_141068bc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63768[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141068bc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141068bc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63768;
    return this;
}
}   // namespace f4m_141068bc0

// @f4 0x141068c60
namespace f4m_141068c60 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068c60

// @f4 0x141068cc0
namespace f4m_141068cc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d63468[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141068cc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141068cc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d63468;
    return this;
}
}   // namespace f4m_141068cc0

// @f4 0x141068d60
namespace f4m_141068d60 {
struct MagicEffect;
struct ChargeRange
{
    float minimum;
    float maximum;
};

struct MagicInventoryItem
{
    const void* dispatchTable;
    uint8_t inventoryState[0x30];
    MagicEffect* effect;
    uint32_t castingFlags;
    float castingCost;
    float charge;
    ChargeRange chargeRange;
};

extern const void* const DAT_142d5c768[];
extern const void* const DAT_142d61368[];

void FUN_14104da80(MagicInventoryItem* destination, const MagicInventoryItem* source);

MagicInventoryItem* FUN_141068d60(MagicInventoryItem* destination, const MagicInventoryItem* source)
{
    FUN_14104da80(destination, source);
    destination->dispatchTable = DAT_142d5c768;
    destination->effect = source->effect;
    destination->castingFlags = source->castingFlags;
    destination->castingCost = source->castingCost;
    destination->charge = source->charge;
    destination->chargeRange = source->chargeRange;
    destination->dispatchTable = DAT_142d61368;
    return destination;
}
}   // namespace f4m_141068d60

// @f4 0x141068dc0
namespace f4m_141068dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61368[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141068dc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141068dc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61368;
    return this;
}
}   // namespace f4m_141068dc0

// @f4 0x141068e60
namespace f4m_141068e60 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068e60

// @f4 0x141068ec0
namespace f4m_141068ec0 {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>:
// builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x14104ffe0, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base_141068ec0 {
public:
    Base_141068ec0() { FUN_14104ffe0(); }
    virtual ~Base_141068ec0();

    void FUN_14104ffe0();  // the base part's constructor body
};

class CombatInventoryItemStaff;    // src: RTTI
class CombatMagicCasterScript;  // src: RTTI

// src: RTTI (class and template arguments from the vtable's name)
template <class A, class B>
class CombatInventoryItemMagicT : public Base_141068ec0 {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class A, class B>
CombatInventoryItemMagicT<A, B>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>::CombatInventoryItemMagicT();
}   // namespace f4m_141068ec0

// @f4 0x141068ef0
namespace f4m_141068ef0 {
extern "C" void FUN_1402f7b50(void* self, uint32_t a, uint32_t b);
extern "C" uint8_t DAT_142c4cc38[];
extern "C" uint8_t DAT_142d5c048[];
extern "C" uint8_t DAT_142d63a68[];
extern "C" volatile long DAT_145c08e70;

struct Cls_141068ef0 {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x14];
    uint32_t unk24;
    uint8_t unk28[8];
    uint32_t unk30;
    uint8_t unk34[0x18];
    uint8_t unk4c[8];
};

extern "C" Cls_141068ef0* FUN_141068ef0(Cls_141068ef0* self)
{
    self->vtable = DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    self->vtable = DAT_142d5c048;
    FUN_1402f7b50(&self->unk10, 0, 0);
    self->unk24 = 0;
    *reinterpret_cast<void**>(&self->unk28[0]) = nullptr;
    self->unk30 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<void**>(&self->unk4c[0]) = nullptr;
    self->vtable = DAT_142d63a68;
    return self;
}
}   // namespace f4m_141068ef0

// @f4 0x141068f60
namespace f4m_141068f60 {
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

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace f4m_141068f60

// @f4 0x141068fc0
namespace f4m_141068fc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d61968[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141068fc0();
};
// Base class constructor.
void FUN_14104ffe0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141068fc0()
{
    FUN_14104ffe0(this);
    vftable = DAT_142d61968;
    return this;
}
}   // namespace f4m_141068fc0
