// src/f4staging/f4blk_141170000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141174000
namespace f4m_141174000 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d730b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174000();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174000()
{
    FUN_1410cb900(this);
    vftable = DAT_142d730b8;
    return this;
}
}   // namespace f4m_141174000

// @f4 0x141174030
namespace f4m_141174030 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d72ff8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174030();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174030()
{
    FUN_1410cb900(this);
    vftable = DAT_142d72ff8;
    return this;
}
}   // namespace f4m_141174030

// @f4 0x141174060
namespace f4m_141174060 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73238[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174060();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174060()
{
    FUN_1410cb900(this);
    vftable = DAT_142d73238;
    return this;
}
}   // namespace f4m_141174060

// @f4 0x141174090
namespace f4m_141174090 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d732f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174090();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174090()
{
    FUN_1410cb900(this);
    vftable = DAT_142d732f8;
    return this;
}
}   // namespace f4m_141174090

// @f4 0x1411740c0
namespace f4m_1411740c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d733b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411740c0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411740c0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d733b8;
    return this;
}
}   // namespace f4m_1411740c0

// @f4 0x1411740f0
namespace f4m_1411740f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73178[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411740f0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411740f0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d73178;
    return this;
}
}   // namespace f4m_1411740f0

// @f4 0x141174120
namespace f4m_141174120 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void FUN_141173cd0(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* FUN_141174120(PartAndValue* object, WordValue value)
{
    FUN_141173cd0(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_141174120

// @f4 0x141174150
namespace f4m_141174150 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void FUN_141173cd0(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* FUN_141174150(PartAndValue* object, WordValue value)
{
    FUN_141173cd0(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_141174150

// @f4 0x141174180
namespace f4m_141174180 {
void FUN_1409b3c00(void* apThis, void* apA, void* apB);

void** FUN_141174180(void** apThis, void* apA, void* apB, void* apC)
{
	FUN_1409b3c00(apThis, apA, apB);
	apThis[2] = apC;
	return apThis;
}
}   // namespace f4m_141174180

// @f4 0x1411741b0
namespace f4m_1411741b0 {
void FUN_1409b3c00(void* apThis, void* apA, void* apB);

void** FUN_1411741b0(void** apThis, void* apA, void* apB, void* apC)
{
	FUN_1409b3c00(apThis, apA, apB);
	apThis[2] = apC;
	return apThis;
}
}   // namespace f4m_1411741b0

// @f4 0x1411741e0
namespace f4m_1411741e0 {
struct Search;

// The helper subobject that stores the owner and its world.
struct Sub
{
    Search* owner;         // 0x00
    void* world;           // 0x08
    uint32_t field10;      // 0x10
    uint8_t flag14;        // 0x14
    float value18;         // 0x18
    uint8_t flag1c;        // 0x1c
};

// The pathing search object.
struct Search
{
    void* vtable;          // 0x000
    unsigned char pad008[0x168];
    void* world;           // 0x170
    unsigned char pad178[0x50];
    int32_t state;         // 0x1c8
    void* owner;           // 0x1d0
    float first;           // 0x1d8
    float second;          // 0x1dc
    float third;           // 0x1e0
    volatile uint8_t flag1e4;  // 0x1e4
    unsigned char pad1e5[3];
    Sub sub;               // 0x1e8
};

extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void* DAT_142d736d8[];
extern "C" void FUN_1411e6950(void* self, void* first, void* second);
extern "C" void FUN_1411ecd60(Sub* sub, Search* owner);
extern "C" float FUN_1409b9eb0(void* world);

// Initialises the search object.
extern "C" Search* FUN_1411741e0(Search* self, void* first, void* second)
{
    FUN_1411e6950(self, first, second);

    self->owner = 0;
    self->first = DAT_145c08da0;
    self->second = DAT_145c08da4;
    self->third = DAT_145c08da8;
    self->flag1e4 = 0;

    Sub* sub = &self->sub;
    sub->owner = 0;
    sub->world = 0;
    sub->flag14 = 0;
    sub->value18 = 0.0f;
    sub->flag1c = 0;
    sub->field10 = 0x10000;

    self->vtable = DAT_142d736d8;
    void** worldVtable = *(void***)self->world;
    typedef bool (*Check)(void* world, void* owner);
    if (!reinterpret_cast<Check>(worldVtable[0x40 / 8])(self->world, self))
        self->state = 2;

    self->owner = self;
    FUN_1411ecd60(sub, self);

    void* world = sub->owner->world;
    sub->value18 = FUN_1409b9eb0(world);
    sub->flag1c = 0;
    return self;
}
}   // namespace f4m_1411741e0

// @f4 0x1411742b0
namespace f4m_1411742b0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
        : x(other.x)
        , y(other.y)
        , z(other.z)
    {
    }
};

extern "C" char DAT_142d73678[];
extern "C" NiPoint3 DAT_145c08da0;

extern "C" void* FUN_1411e6950(void* self, void* apBuilder, const void* arspRequest);
extern "C" void FUN_1411ecd60(void* self, void* search);

struct CombatNavmeshSearch;

struct VirtualObj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual bool f8(CombatNavmeshSearch*);
};

struct CombatNavmeshSearch {
    void* vtable;
    uint8_t pad8[0x168];
    VirtualObj* goal;
    uint8_t pad178[0x50];
    uint32_t status;
    uint32_t pad1cc;

    CombatNavmeshSearch(void* apBuilder, const void* arspRequest)
    {
        FUN_1411e6950(this, apBuilder, arspRequest);
    }
};

struct GoalPolicy {
    void* search;
    NiPoint3 pos;
    uint8_t flag;
    uint8_t pad15[3];

    GoalPolicy()
        : search(0)
        , pos(DAT_145c08da0)
        , flag(0)
    {
    }
};

struct SearchPolicy {
    uint64_t a;
    uint64_t b;
    uint16_t c;
    uint8_t d;
    uint8_t e;
    uint8_t f;

    SearchPolicy()
        : a(0)
        , b(0)
        , c(0)
        , d(1)
        , e(0)
        , f(0)
    {
    }
};

struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {
    CombatNavmeshSearchT(void* apBuilder, const void* arspRequest);
};

CombatNavmeshSearchT::CombatNavmeshSearchT(void* apBuilder, const void* arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
    , GoalPolicy()
    , SearchPolicy()
{
    ((void**)this)[0] = DAT_142d73678;
    if (!goal->f8(this))
    {
        status = 2;
    }
    search = this;
    FUN_1411ecd60(static_cast<SearchPolicy*>(this), this);
}
}   // namespace f4m_1411742b0

// @f4 0x141174370
namespace f4m_141174370 {
extern "C" void FUN_1411e6950(void* self);
extern "C" void FUN_1411ec750(void* self, void* arg);
extern "C" void FUN_1411ecd60(void* self, void* arg);
extern "C" float FUN_1409b9eb0(void* self);
extern "C" void* DAT_142d735b8;

struct Cls_141174370 {
    void* vtable;
    uint8_t unk08[0x168];
    void* unk170;
    uint8_t unk178[0x50];
    uint32_t unk1c8;
    void* unk1d0;
    uint8_t unk1d8[0x20];
    void* unk1f8;
    uint8_t unk200[0x10];
    void* unk210;
    void* unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225[3];
    uint32_t unk228;
    uint8_t unk22c;
    uint8_t unk22d[3];
};

struct Sub_141174370 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[3];
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" Cls_141174370* FUN_141174370(Cls_141174370* self)
{
    FUN_1411e6950(self);
    self->unk1d0 = nullptr;
    self->unk1f8 = nullptr;
    Sub_141174370* rdi = reinterpret_cast<Sub_141174370*>(reinterpret_cast<uint8_t*>(self) + 0x210);
    rdi->unk00 = nullptr;
    rdi->unk08 = nullptr;
    rdi->unk14 = 0;
    rdi->unk18 = 0;
    rdi->unk1c = 0;
    rdi->unk10 = 0x10000;
    void* p170 = self->unk170;
    self->vtable = &DAT_142d735b8;
    void** vtbl = *reinterpret_cast<void***>(p170);
    bool ok = reinterpret_cast<bool(*)(void*, void*)>(vtbl[8])(p170, self);
    if (!ok) {
        self->unk1c8 = 2;
    }
    self->unk1d0 = self;
    void* p170b = self->unk170;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    FUN_1411ec750(&self->unk1d0, p170b);
    void* p = self->unk1d0;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x168);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0xad) = 1;
    FUN_1411ecd60(rdi, self);
    void* s = rdi->unk00;
    void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x170);
    float f = FUN_1409b9eb0(t);
    rdi->unk1c = 0;
    *reinterpret_cast<float*>(&rdi->unk18) = f;
    return self;
}
}   // namespace f4m_141174370

// @f4 0x141174510
namespace f4m_141174510 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73738[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174510();
};
// Base class constructor.
void FUN_1411741e0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174510()
{
    FUN_1411741e0(this);
    vftable = DAT_142d73738;
    return this;
}
}   // namespace f4m_141174510

// @f4 0x141174540
namespace f4m_141174540 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73618[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174540();
};
// Base class constructor.
void FUN_141174370(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174540()
{
    FUN_141174370(this);
    vftable = DAT_142d73618;
    return this;
}
}   // namespace f4m_141174540

// @f4 0x141174570
namespace f4m_141174570 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d73518[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141174570();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141174570()
{
    FUN_1411e6330(this);
    vftable = DAT_142d73518;
    return this;
}
}   // namespace f4m_141174570

// @f4 0x1411745a0
namespace f4m_1411745a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d734d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411745a0();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411745a0()
{
    FUN_1411e6330(this);
    vftable = DAT_142d734d8;
    return this;
}
}   // namespace f4m_1411745a0

// @f4 0x141174720
namespace f4m_141174720 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_141174720(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
    }
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value181;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value261;
    const uint16_t value341 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value341));
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value421;
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value481;
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value541;
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value601;
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value681 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value681;
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value851;
    const uint32_t value911 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value911;
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value971;
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1031;
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = value1111;
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = value1191;
    return arg1;
}
}   // namespace f4m_141174720

// @f4 0x1411747b0
namespace f4m_1411747b0 {
struct Cls_1411747b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a[6];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c[4];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint8_t unk44[4];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct Src_1411747b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[6];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

struct Src2_1411747b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct RefCounted_1411747b0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1411747b0* FUN_1411747b0(Cls_1411747b0* self, Src_1411747b0* src, Src2_1411747b0* src2)
{
    self->unk00 = 0;
    self->unk08 = src->unk00;
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
    self->unk20 = src->unk18;
    self->unk24 = src->unk1c;
    self->unk28 = src->unk20;
    self->unk30 = src->unk28;
    void* p = src->unk28;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1411747b0*>(p)->refCount);
    }
    self->unk30 = p;
    self->unk38 = src->unk30;
    self->unk3c = src->unk34;
    self->unk40 = src->unk38;
    self->unk48 = src2->unk00;
    self->unk50 = src2->unk08;
    self->unk58 = src2->unk10;
    return self;
}
}   // namespace f4m_1411747b0

// @f4 0x141174830
namespace f4m_141174830 {
uint64_t * FUN_141174830(uint64_t *argument1)



{

  *argument1 = 0;

  argument1[1] = 0;

  argument1[6] = 0;

  argument1[9] = 0;

  argument1[10] = 0;

  *(uint8_t *)((int64_t)argument1 + 0x5c) = 0;

  *(uint32_t *)(argument1 + 0xb) = 0x10000;

  return argument1;

}
}   // namespace f4m_141174830

// @f4 0x141174860
namespace f4m_141174860 {
// A reference-counted object with the count at +0x08.  src: reasoned name
struct RefCounted
{
    void* m_pVtable;           // +0x00
    volatile long m_refCount;  // +0x08
};

// The path data copied from the source.  src: reasoned name
struct CombatPathSource
{
    RefCounted* m_pObject;  // +0x00
    uint64_t m_field08;     // +0x08
    int32_t m_field10;      // +0x10
    int32_t m_field14;      // +0x14
    int32_t m_field18;      // +0x18
    uint8_t m_field1c;      // +0x1c
    uint8_t m_auGap1d[3];   // +0x1d
    void* m_field20;        // +0x20
    void* m_field28;        // +0x28
    void* m_field30;        // +0x30
};

// A combat path; only the fields this copy touches.  src: reasoned name
struct CombatPath
{
    void* m_pVtable;          // +0x000
    uint8_t m_auGap08[0xc8];
    RefCounted* m_pFieldD0;   // +0x0d0
    uint64_t m_fieldD8;       // +0x0d8
    int32_t m_fieldE0;        // +0x0e0
    int32_t m_fieldE4;        // +0x0e4
    int32_t m_fieldE8;        // +0x0e8
    uint8_t m_fieldEC;        // +0x0ec
    uint8_t m_auGapED[3];     // +0x0ed
    void* m_fieldF0;          // +0x0f0
    void* m_fieldF8;          // +0x0f8
    void* m_field100;         // +0x100
};

extern "C" void FUN_140860220(CombatPath* self, void* a2, void* a5, void* a4);
extern "C" unsigned char DAT_142d72ef8[];  // ??_7?$CombatPathT@...@@6B@

// Copy-constructs a path from the request source, sharing its referenced
// object and installing the derived vtable.  src: reasoned name
CombatPath* CombatPath_Copy(CombatPath* self, void* a2, CombatPathSource* src, void* a4, void* a5)
{
    FUN_140860220(self, a2, a5, a4);

    self->m_pFieldD0 = src->m_pObject;
    if (src->m_pObject)
        _InterlockedIncrement(&src->m_pObject->m_refCount);
    self->m_fieldD8 = src->m_field08;
    self->m_fieldE0 = src->m_field10;
    self->m_fieldE4 = src->m_field14;
    self->m_fieldE8 = src->m_field18;
    self->m_fieldEC = src->m_field1c;
    self->m_fieldF0 = src->m_field20;
    self->m_fieldF8 = src->m_field28;
    self->m_field100 = src->m_field30;
    self->m_pVtable = DAT_142d72ef8;
    return self;
}
}   // namespace f4m_141174860

// @f4 0x141174900
namespace f4m_141174900 {
// src: modding community (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern NiPoint3 DAT_145c08da0;
extern const void* DAT_142d72ef8[];

void FUN_1408602c0(void* path);

struct PathRequestState
{
    void* unk00;
    void* unk08;
    NiPoint3 location;
    bool unk1C;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    bool unk34;

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        location = DAT_145c08da0;
        unk1C = false;
        unk20 = 0;
        unk28 = 0;
        unk34 = false;
        uint32_t* slot = &unk30;
        *slot = 0x10000;
    }
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> (src: RTTI vtable)
struct CoveredPathFindValidLocation
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    PathRequestState request;

    CoveredPathFindValidLocation* FUN_141174900();
};

CoveredPathFindValidLocation* CoveredPathFindValidLocation::FUN_141174900()
{
    FUN_1408602c0(this);
    request.Init();
    vtable = DAT_142d72ef8;
    return this;
}
}   // namespace f4m_141174900

// @f4 0x141174990
namespace f4m_141174990 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_141174990

// @f4 0x141174a10
namespace f4m_141174a10 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern char DAT_142d72a58;
void FUN_1408602c0(void*);

void* FUN_141174a10(void* apArg1)
{
    FUN_1408602c0(apArg1);
    *(void**)((uint8_t*)apArg1 + 0xd0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xd8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x100) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x118) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x120) = nullptr;
    *(uint8_t*)((uint8_t*)apArg1 + 0x12c) = 0;
    *(int*)((uint8_t*)apArg1 + 0x128) = 0x10000;
    *(float*)((uint8_t*)apArg1 + 0x130) = DAT_145c08da0;
    *(float*)((uint8_t*)apArg1 + 0x134) = DAT_145c08da4;
    *(float*)((uint8_t*)apArg1 + 0x138) = DAT_145c08da8;
    *(void**)((uint8_t*)apArg1 + 0x140) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0x148) = DAT_142d79a04;
    ((void**)apArg1)[0] = (void*)&DAT_142d72a58;
    return apArg1;
}
}   // namespace f4m_141174a10

// @f4 0x141174ab0
namespace f4m_141174ab0 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141174ab0

// @f4 0x141174b50
namespace f4m_141174b50 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // default point

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void FUN_1408603e0(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { FUN_1408603e0(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};

class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(DAT_145c08da0), unk1c(0), unk20(0), unk28(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    NiPoint3 position;     // +10
    bool unk1c;            // +1c
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace f4m_141174b50

// @f4 0x141174be0
namespace f4m_141174be0 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_141174be0

// @f4 0x141174c60
namespace f4m_141174c60 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern char DAT_142d72958;
void FUN_1408603e0(void*);

void* FUN_141174c60(void* apArg1)
{
    FUN_1408603e0(apArg1);
    *(void**)((uint8_t*)apArg1 + 0x98) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xa0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xc8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xe0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xe8) = nullptr;
    *(uint8_t*)((uint8_t*)apArg1 + 0xf4) = 0;
    *(int*)((uint8_t*)apArg1 + 0xf0) = 0x10000;
    *(float*)((uint8_t*)apArg1 + 0xf8) = DAT_145c08da0;
    *(float*)((uint8_t*)apArg1 + 0xfc) = DAT_145c08da4;
    *(float*)((uint8_t*)apArg1 + 0x100) = DAT_145c08da8;
    *(void**)((uint8_t*)apArg1 + 0x108) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0x110) = DAT_142d79a04;
    ((void**)apArg1)[0] = (void*)&DAT_142d72958;
    return apArg1;
}
}   // namespace f4m_141174c60

// @f4 0x141174d00
namespace f4m_141174d00 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141174d00

// @f4 0x141174da0
namespace f4m_141174da0 {
struct PathVtable;
extern const PathVtable DAT_142d72cf8;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Point3
{
    float x;
    float y;
    float z;

    void Set(const float& newX, const float& newY, const float& newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct CombatCoveredPath
{
    const PathVtable* dispatch;
    uint32_t referenceCount;
    uint8_t coveredPathState[0x6c];
};

void FUN_1408ab420(CombatCoveredPath* path);

struct CombatPath : CombatCoveredPath
{
    void* request;
    void* goal;
    Point3 destination;
    bool hasDestination;
    void* searchContext;
    void* goalContext;
    uint32_t searchFlags;
    bool complete;

    CombatPath* FUN_141174da0();
};

CombatPath* CombatPath::FUN_141174da0()
{
    FUN_1408ab420(this);
    request = 0;
    goal = 0;
    destination.Set(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    hasDestination = false;
    searchContext = 0;
    goalContext = 0;
    complete = false;
    searchFlags = 0x10000;
    dispatch = &DAT_142d72cf8;
    return this;
}
}   // namespace f4m_141174da0

// @f4 0x141174e30
namespace f4m_141174e30 {
// Where a combat path should end.  src: RTTI (template argument of the path class)
class CombatPathDestinationLocation
{
public:
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    uint64_t field_10;
    int32_t field_18;
};

// The request object the path owns.
struct CombatPathRequest
{
    uint8_t storage[0x60];
};

// A combat path that walks a covered path to a destination location: the shared path part, the request it owns
// and a copy of the destination.
struct CombatPath
{
    void* vtable;
    uint8_t shared[0x70];
    CombatPathRequest request;
    CombatPathDestinationLocation destination;
};

void FUN_1408ab4a0(CombatPath* path, void* source, void* context, const CombatPathDestinationLocation& destination);
void FUN_141174720(CombatPathRequest* request, void* owner);

// Vtable of the covered-path class for a return-to-combat-area goal and a location destination.
extern char DAT_142d72858;

CombatPath* FUN_141174e30(CombatPath* path, void* source, void* owner, const CombatPathDestinationLocation& destination,
                          void* context)
{
    FUN_1408ab4a0(path, source, context, destination);
    FUN_141174720(&path->request, owner);
    path->destination.field_00 = destination.field_00;
    path->destination.field_04 = destination.field_04;
    path->destination.field_08 = destination.field_08;
    path->destination.field_10 = destination.field_10;
    path->destination.field_18 = destination.field_18;
    path->vtable = &DAT_142d72858;
    return path;
}
}   // namespace f4m_141174e30

// @f4 0x141174eb0
namespace f4m_141174eb0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern char DAT_142d72858;
void FUN_1408ab420(void*);

void* FUN_141174eb0(void* apArg1)
{
    FUN_1408ab420(apArg1);
    *(void**)((uint8_t*)apArg1 + 0x78) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x80) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xa8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xc0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0xc8) = nullptr;
    *(uint8_t*)((uint8_t*)apArg1 + 0xd4) = 0;
    *(int*)((uint8_t*)apArg1 + 0xd0) = 0x10000;
    *(float*)((uint8_t*)apArg1 + 0xd8) = DAT_145c08da0;
    *(float*)((uint8_t*)apArg1 + 0xdc) = DAT_145c08da4;
    *(float*)((uint8_t*)apArg1 + 0xe0) = DAT_145c08da8;
    *(void**)((uint8_t*)apArg1 + 0xe8) = nullptr;
    *(float*)((uint8_t*)apArg1 + 0xf0) = DAT_142d79a04;
    ((void**)apArg1)[0] = (void*)&DAT_142d72858;
    return apArg1;
}
}   // namespace f4m_141174eb0

// @f4 0x141174f50
namespace f4m_141174f50 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141174f50
