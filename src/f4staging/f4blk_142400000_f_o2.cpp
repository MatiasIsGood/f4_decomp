// src/f4staging/f4blk_142400000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14240f5a0
namespace f4m_14240f5a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17f60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f5a0();
};
// Base class constructor.
void FUN_142216aa0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f5a0()
{
    FUN_142216aa0(this);
    vftable = DAT_142f17f60;
    return this;
}
}   // namespace f4m_14240f5a0

// @f4 0x14240f5d0
namespace f4m_14240f5d0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f17fc0[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142eaf208[];

Object* FUN_14240f5d0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f17fc0;
	apThis->pVtable50 = DAT_142eaf208;
	return apThis;
}
}   // namespace f4m_14240f5d0

// @f4 0x14240f600
namespace f4m_14240f600 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17ee0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f600();
};
// Base class constructor.
void FUN_142216d00(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f600()
{
    FUN_142216d00(this);
    vftable = DAT_142f17ee0;
    return this;
}
}   // namespace f4m_14240f600

// @f4 0x14240f630
namespace f4m_14240f630 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17e20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f630();
};
// Base class constructor.
void FUN_142216d30(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f630()
{
    FUN_142216d30(this);
    vftable = DAT_142f17e20;
    return this;
}
}   // namespace f4m_14240f630

// @f4 0x14240f660
namespace f4m_14240f660 {
extern char DAT_142f188e0;      // the games vtable for this class
extern void FUN_142166e80(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14240f660 {
public:
    void* vtbl;                 // +0x00

    Cls14240f660* FUN_14240f660();
};

Cls14240f660* Cls14240f660::FUN_14240f660()
{
    FUN_142166e80(this);
    vtbl = &DAT_142f188e0;
    return this;
}
}   // namespace f4m_14240f660

// @f4 0x14240f690
namespace f4m_14240f690 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18860[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f690();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f690()
{
    FUN_142166ee0(this);
    vftable = DAT_142f18860;
    return this;
}
}   // namespace f4m_14240f690

// @f4 0x14240f6c0
namespace f4m_14240f6c0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};
extern void* DAT_142f187c0[];
void FUN_142166f40(Object* apThis);

Object* FUN_14240f6c0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f187c0;
	apThis->u40 = 0xffffffffffffffff;
	apThis->u48 = 0xffffffffffffffff;
	apThis->u50 = 0xffffffffffffffff;
	apThis->u58 = 0xffffffffffffffff;
	apThis->u60 = 0xffffffffffffffff;
	return apThis;
}
}   // namespace f4m_14240f6c0

// @f4 0x14240f710
namespace f4m_14240f710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f185e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f710();
};
// Base class constructor.
void FUN_142216aa0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f710()
{
    FUN_142216aa0(this);
    vftable = DAT_142f185e0;
    return this;
}
}   // namespace f4m_14240f710

// @f4 0x14240f740
namespace f4m_14240f740 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
	void** pVtable70;
	void** pVtable78;
	void** pVtable80;
	void** pVtable88;
};
extern void* DAT_142f18640[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142f18708[];
extern void* DAT_142f18720[];
extern void* DAT_142f18738[];
extern void* DAT_142f18750[];
extern void* DAT_142f18760[];
extern void* DAT_142f18778[];
extern void* DAT_142f18790[];
extern void* DAT_142f187a8[];

Object* FUN_14240f740(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f18640;
	apThis->pVtable50 = DAT_142f18708;
	apThis->pVtable58 = DAT_142f18720;
	apThis->pVtable60 = DAT_142f18738;
	apThis->pVtable68 = DAT_142f18750;
	apThis->pVtable70 = DAT_142f18760;
	apThis->pVtable78 = DAT_142f18778;
	apThis->pVtable80 = DAT_142f18790;
	apThis->pVtable88 = DAT_142f187a8;
	return apThis;
}
}   // namespace f4m_14240f740

// @f4 0x14240f7c0
namespace f4m_14240f7c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f7c0();
};
// Base class constructor.
void FUN_142216d00(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f7c0()
{
    FUN_142216d00(this);
    vftable = DAT_142f18560;
    return this;
}
}   // namespace f4m_14240f7c0

// @f4 0x14240f7f0
namespace f4m_14240f7f0 {
extern "C" void FUN_142216d30(void* self);
extern "C" void* DAT_142f184a0;

struct Obj_14240f7f0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

extern "C" void* FUN_14240f7f0(Obj_14240f7f0* self)
{
    FUN_142216d30(self);
    self->vtable = &DAT_142f184a0;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    uint8_t* r = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x208)) + 0x40;
    self->unk60 = r;
    ++*reinterpret_cast<uint32_t*>(r + 0x18);
    return self;
}
}   // namespace f4m_14240f7f0

// @f4 0x14240f840
namespace f4m_14240f840 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18940[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f840();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f840()
{
    FUN_142216d90(this);
    vftable = DAT_142f18940;
    return this;
}
}   // namespace f4m_14240f840

// @f4 0x14240f870
namespace f4m_14240f870 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f189a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f870();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f870()
{
    FUN_14205f840(this);
    vftable = DAT_142f189a0;
    return this;
}
}   // namespace f4m_14240f870

// @f4 0x14240f8a0
namespace f4m_14240f8a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f175e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f8a0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f8a0()
{
    FUN_142166e80(this);
    vftable = DAT_142f175e0;
    return this;
}
}   // namespace f4m_14240f8a0

// @f4 0x14240f8d0
namespace f4m_14240f8d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17640[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f8d0();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f8d0()
{
    FUN_14205f840(this);
    vftable = DAT_142f17640;
    return this;
}
}   // namespace f4m_14240f8d0

// @f4 0x14240f900
namespace f4m_14240f900 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f900();
};
// Base class constructor.
void FUN_142217550(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f900()
{
    FUN_142217550(this);
    vftable = DAT_142f17c90;
    return this;
}
}   // namespace f4m_14240f900

// @f4 0x14240f930
namespace f4m_14240f930 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f930();
};
// Base class constructor.
void FUN_1422175c0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f930()
{
    FUN_1422175c0(this);
    vftable = DAT_142f17c10;
    return this;
}
}   // namespace f4m_14240f930

// @f4 0x14240f960
namespace f4m_14240f960 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned int uiValue;
};
extern void* DAT_142f17b50[];
void FUN_1422175f0(Object* apThis);

Object* FUN_14240f960(Object* apThis)
{
	FUN_1422175f0(apThis);
	apThis->pVtable = DAT_142f17b50;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240f960

// @f4 0x14240f990
namespace f4m_14240f990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17380[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240f990();
};
// Base class constructor.
void FUN_142216aa0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240f990()
{
    FUN_142216aa0(this);
    vftable = DAT_142f17380;
    return this;
}
}   // namespace f4m_14240f990

// @f4 0x14240f9c0
namespace f4m_14240f9c0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f173e0[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142eaf158[];

Object* FUN_14240f9c0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f173e0;
	apThis->pVtable50 = DAT_142eaf158;
	return apThis;
}
}   // namespace f4m_14240f9c0

// @f4 0x14240f9f0
namespace f4m_14240f9f0 {
// Base-object initialiser for this record.
void FUN_142216d00(void* self);

// Static description object this record points at.
extern uint8_t DAT_142f17300;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* FUN_14240f9f0(DescribedObject* self)
{
    FUN_142216d00(self);
    self->unk00 = &DAT_142f17300;
    return self;
}
}   // namespace f4m_14240f9f0

// @f4 0x14240fa20
namespace f4m_14240fa20 {
extern "C" void FUN_142216d30(void* self);
extern "C" void* DAT_142f17240;

struct Cls_14240fa20 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    uint8_t unk30[0x2c];
    uint8_t flags5c;
    uint8_t unk5d[3];
    void* ptr60;
    uint32_t unk68;
};

extern "C" Cls_14240fa20* FUN_14240fa20(Cls_14240fa20* self)
{
    FUN_142216d30(self);
    self->vtable = &DAT_142f17240;
    void* p = self->ptr28;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    uint8_t* s = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x208)) + 0x40;
    self->ptr60 = s;
    ++*reinterpret_cast<uint32_t*>(s + 0x18);
    self->flags5c = (self->flags5c & 0xFE) | 2;
    self->unk68 = 0;
    return self;
}
}   // namespace f4m_14240fa20

// @f4 0x14240fa80
namespace f4m_14240fa80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240fa80();
};
// Base class constructor.
void FUN_142217750(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240fa80()
{
    FUN_142217750(this);
    vftable = DAT_142f17a20;
    return this;
}
}   // namespace f4m_14240fa80

// @f4 0x14240fab0
namespace f4m_14240fab0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};
extern void* DAT_142f17a80[];
void FUN_14205f840(Object* apThis);

Object* FUN_14240fab0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f17a80;
	apThis->u50 = 0;
	apThis->u54 = 1;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace f4m_14240fab0

// @f4 0x14240faf0
namespace f4m_14240faf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f179a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240faf0();
};
// Base class constructor.
void FUN_142217880(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240faf0()
{
    FUN_142217880(this);
    vftable = DAT_142f179a0;
    return this;
}
}   // namespace f4m_14240faf0

// @f4 0x14240fb20
namespace f4m_14240fb20 {
struct Object
{
	void** pVtable;
	char pad08[0x80];
	unsigned __int64 u88;
	unsigned int u90;
};
extern void* DAT_142f178e0[];
void FUN_1422178b0(Object* apThis);

Object* FUN_14240fb20(Object* apThis)
{
	FUN_1422178b0(apThis);
	apThis->pVtable = DAT_142f178e0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_14240fb20

// @f4 0x14240fb50
namespace f4m_14240fb50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16e60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240fb50();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240fb50()
{
    FUN_142166e80(this);
    vftable = DAT_142f16e60;
    return this;
}
}   // namespace f4m_14240fb50

// @f4 0x14240fb80
namespace f4m_14240fb80 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};
extern void* DAT_142f16ec0[];
void FUN_14205f840(Object* apThis);

Object* FUN_14240fb80(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f16ec0;
	apThis->u50 = 1;
	apThis->u54 = 2;
	apThis->u58 = 4;
	apThis->u5c = 8;
	return apThis;
}
}   // namespace f4m_14240fb80

// @f4 0x14240fbc0
namespace f4m_14240fbc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18370[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240fbc0();
};
// Base class constructor.
void FUN_1422180b0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240fbc0()
{
    FUN_1422180b0(this);
    vftable = DAT_142f18370;
    return this;
}
}   // namespace f4m_14240fbc0

// @f4 0x14240fbf0
namespace f4m_14240fbf0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f183d0[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142eb3558[];
extern void* DAT_142eb3568[];

Object* FUN_14240fbf0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f183d0;
	apThis->pVtable50 = DAT_142eb3558;
	apThis->pVtable58 = DAT_142eb3568;
	return apThis;
}
}   // namespace f4m_14240fbf0

// @f4 0x14240fc30
namespace f4m_14240fc30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f182f0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240fc30();
};
// Base class constructor.
void FUN_142218120(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240fc30()
{
    FUN_142218120(this);
    vftable = DAT_142f182f0;
    return this;
}
}   // namespace f4m_14240fc30

// @f4 0x14240fc60
namespace f4m_14240fc60 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};
extern "C" void* DAT_142f18230;
void FUN_142218150(void* entry);
struct EntryObject {
    void* vtable;
    unsigned char reserved[0x60];
    PairOfUInt32 lock;
};
EntryObject* FUN_14240fc60(EntryObject* self) {
    FUN_142218150(self);
    self->vtable = &DAT_142f18230;
    self->lock.first = 0;
    self->lock.second = 0;
    return self;
}
}   // namespace f4m_14240fc60

// @f4 0x14240fc90
namespace f4m_14240fc90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240fc90();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240fc90()
{
    FUN_142166e80(this);
    vftable = DAT_142f17710;
    return this;
}
}   // namespace f4m_14240fc90

// @f4 0x14240fcc0
namespace f4m_14240fcc0 {
struct LabelStyleBase {
    void* vtable;
    char pad[0x48];
};

struct LabelStyle : LabelStyleBase {
    const char* vAlign0;
    const char* unitA0;
    const char* hAlign0;
    const char* vAlign1;
    const char* autoSize0;
    const char* fitMode;
    void* handler;
    const char* autoSize1;
    const char* unitA1;
    const char* hAlign1;
    const char* vAlign2;
};

extern void FUN_14205f840(LabelStyle* self);
extern char DAT_142f17770[];
extern char DAT_142f17840[];
extern char DAT_142d19ca4[];

LabelStyle* FUN_14240fcc0(LabelStyle* self)
{
    FUN_14205f840(self);
    self->vtable = DAT_142f17770;
    self->vAlign0 = "none";
    self->unitA0 = DAT_142d19ca4;
    self->hAlign0 = "center";
    self->vAlign1 = "bottom";
    self->autoSize0 = "none";
    self->fitMode = "shrink";
    self->handler = DAT_142f17840;
    self->autoSize1 = "none";
    self->unitA1 = DAT_142d19ca4;
    self->hAlign1 = "center";
    self->vAlign2 = "bottom";
    return self;
}
}   // namespace f4m_14240fcc0

// @f4 0x14240fd80
namespace f4m_14240fd80 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_14240fd80 {
    void** data;
    uint64_t count;
};

extern "C" void FUN_14240fd80(Cls_14240fd80* self)
{
    uint64_t rdi = self->count;
    void** rbx = self->data + (rdi - 1);
    if (rdi != 0) {
        do {
            void* rcx = *rbx;
            if (rcx != nullptr) {
                if (reinterpret_cast<uintptr_t>(rcx) & 1) {
                    *rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rcx) - 1);
                } else {
                    uint32_t eax = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
                    if ((eax & 0x3fffff) != 0) {
                        eax -= 1;
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20) = eax;
                        FUN_1420c6790(rcx);
                    }
                }
            }
            rbx -= 1;
            --rdi;
        } while (rdi != 0);
    }
    void* rdx = self->data;
    if (rdx != nullptr) {
        void* rcx = DAT_146577eb0;
        void** rax = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(rax[0xc])(rcx, rdx);
    }
}
}   // namespace f4m_14240fd80

// @f4 0x14240feb0
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void FUN_1421aca00(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void FUN_14240feb0();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to FUN_1421aca00.
void CountedPair_14240feb0::FUN_14240feb0()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		FUN_1421aca00(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		FUN_1421aca00(first);
}
}   // namespace f4m_14240feb0

// @f4 0x14240ff70
namespace f4m_14240ff70 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_14240ff70(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_14240ff70
