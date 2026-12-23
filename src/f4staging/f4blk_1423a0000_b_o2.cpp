// src/f4staging/f4blk_1423a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ab060
namespace f4m_1423ab060 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult  // src: Scaleform SDK
			{
			public:
				bool result;
			};

			class VM  // src: Scaleform SDK
			{
			public:
				bool IsException() const { return exception; }

				uint8_t unk00[0xA8];
				bool    exception;  // A8
			};

			class Value  // src: Scaleform SDK
			{
			public:
				CheckResult Convert2Number(double& a_result) const;

				uint8_t raw[0x20];
			};

			template <class T1, class T2>
			struct DefArgs2  // src: Scaleform SDK
			{
				T1 _1;  // 00
				T2 _2;  // 08
			};

			template <class T1, class T2, class T3>
			struct DefArgs3 : public DefArgs2<T1, T2>  // src: Scaleform SDK
			{
				T3 _3;  // 10
			};

			template <class R, class T1, class T2>
			class UnboxArgV2  // src: Scaleform SDK
			{
			public:
				UnboxArgV2(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs2<T1, T2>& a_defaults);

				VM*    vm;      // 00
				Value* result;  // 08
				R      r;       // 10
				T1     _1;      // 18
				T2     _2;      // 20
			};

			template <class R, class T1, class T2, class T3>
			class UnboxArgV3 : public UnboxArgV2<R, T1, T2>  // src: Scaleform SDK
			{
			public:
				UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<T1, T2, T3>& a_defaults);

				T3 _3;  // 28
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

template <>
UnboxArgV3<double, double, double, double>::UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<double, double, double>& a_defaults) :
	UnboxArgV2<double, double, double>(a_vm, a_result, a_argc, a_argv, a_defaults),
	_3(a_defaults._3)
{
	if (!a_vm.IsException() && a_argc > 2)
		a_argv[2].Convert2Number(_3);
}
}   // namespace f4m_1423ab060

// @f4 0x1423ab0f0
namespace f4m_1423ab0f0 {
struct Source {
    uint8_t unk00[0xa8];
    bool locked;
};

struct Settings {
    uint64_t unk00;
    bool enabled;
};

struct Context {
    uint8_t unk00[0x40];
    uint8_t options[8];
};

bool FUN_142086f10(void* options);

struct Request {
    Request* FUN_1423aacf0(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);
    Request* FUN_1423ab0f0(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);

    uint8_t unk00[0x28];
    bool enabled;
};

// Initialises the request and resolves whether it is enabled.
Request* Request::FUN_1423ab0f0(Source* source, void* target, uint32_t mode, Context* context, Settings* settings) {
    FUN_1423aacf0(source, target, mode, context, settings);
    enabled = settings->enabled;
    if (!source->locked && mode > 2) {
        enabled = FUN_142086f10(context->options);
    }
    return this;
}
}   // namespace f4m_1423ab0f0

// @f4 0x1423ab170
namespace f4m_1423ab170 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f039c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab170();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab170()
{
    FUN_142166e80(this);
    vftable = DAT_142f039c0;
    return this;
}
}   // namespace f4m_1423ab170

// @f4 0x1423ab1a0
namespace f4m_1423ab1a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f03a20[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142de34d0[];
extern void* DAT_142c9d3f8[];

Object* FUN_1423ab1a0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f03a20;
	apThis->pVtable50 = DAT_142de34d0;
	apThis->pVtable58 = DAT_142c9d3f8;
	return apThis;
}
}   // namespace f4m_1423ab1a0

// @f4 0x1423ab1e0
namespace f4m_1423ab1e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03c10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab1e0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab1e0()
{
    FUN_142166e80(this);
    vftable = DAT_142f03c10;
    return this;
}
}   // namespace f4m_1423ab1e0

// @f4 0x1423ab210
namespace f4m_1423ab210 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03b90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab210();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab210()
{
    FUN_142166ee0(this);
    vftable = DAT_142f03b90;
    return this;
}
}   // namespace f4m_1423ab210

// @f4 0x1423ab240
namespace f4m_1423ab240 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};
extern void* DAT_142f03af0[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423ab240(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f03af0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_1423ab240

// @f4 0x1423ab300
namespace f4m_1423ab300 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03da0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab300();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab300()
{
    FUN_142166e80(this);
    vftable = DAT_142f03da0;
    return this;
}
}   // namespace f4m_1423ab300

// @f4 0x1423ab330
namespace f4m_1423ab330 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03e00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab330();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab330()
{
    FUN_14205f840(this);
    vftable = DAT_142f03e00;
    return this;
}
}   // namespace f4m_1423ab330

// @f4 0x1423ab360
namespace f4m_1423ab360 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03d20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab360();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab360()
{
    FUN_142166ee0(this);
    vftable = DAT_142f03d20;
    return this;
}
}   // namespace f4m_1423ab360

// @f4 0x1423ab390
namespace f4m_1423ab390 {
struct SharedRefBase
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t refCount;          
};

struct Subsystem208
{
    uint8_t unk000[0x208];
    SharedRefBase* shared;      
};

struct ParentNode
{
    uint8_t unk00[0x10];
    Subsystem208* subsystem;    
};

struct OwnerObject
{
    uint8_t unk00[0x80];
    ParentNode* parent;         
};

struct ContextObject
{
    void* vtable;               
    uint8_t unk08[0x38];
    SharedRefBase* ref40;       
    SharedRefBase* ref48;       
    SharedRefBase* ref50;       
    SharedRefBase* ref58;       
};

void FUN_142166f40(ContextObject* context, OwnerObject* owner, void* unused);
extern void* DAT_142f03c70[];

ContextObject* FUN_1423ab390(ContextObject* context, OwnerObject* owner, void* unused)
{
    FUN_142166f40(context, owner, unused);
    context->vtable = DAT_142f03c70;
    (&context->ref40)[0] = 0;

    SharedRefBase* ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref48 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref50 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref58 = ref;
    ref->refCount++;

    return context;
}
}   // namespace f4m_1423ab390

// @f4 0x1423ab420
namespace f4m_1423ab420 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03f40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab420();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab420()
{
    FUN_142166e80(this);
    vftable = DAT_142f03f40;
    return this;
}
}   // namespace f4m_1423ab420

// @f4 0x1423ab450
namespace f4m_1423ab450 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f03fa0[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142f03728[];
extern void* DAT_142f03ec8[];
extern void* DAT_142f03730[];
extern void* DAT_142f03ed8[];

Object* FUN_1423ab450(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f03fa0;
	apThis->pVtable50 = DAT_142f03728;
	apThis->pVtable58 = DAT_142f03ec8;
	apThis->pVtable60 = DAT_142f03730;
	apThis->pVtable68 = DAT_142f03ed8;
	return apThis;
}
}   // namespace f4m_1423ab450

// @f4 0x1423ab4a0
namespace f4m_1423ab4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04070[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab4a0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab4a0()
{
    FUN_142166e80(this);
    vftable = DAT_142f04070;
    return this;
}
}   // namespace f4m_1423ab4a0

// @f4 0x1423ab4d0
namespace f4m_1423ab4d0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f040d0[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142f03ee0[];
extern void* DAT_142f03ee8[];

Object* FUN_1423ab4d0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f040d0;
	apThis->pVtable50 = DAT_142f03ee0;
	apThis->pVtable58 = DAT_142f03ee8;
	return apThis;
}
}   // namespace f4m_1423ab4d0

// @f4 0x1423ab570
namespace f4m_1423ab570 {
// Base-object initialiser for this record.
void FUN_142166e80(void* self);

// Static description object this record points at.
extern uint8_t DAT_142f041a0;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* FUN_1423ab570(DescribedObject* self)
{
    FUN_142166e80(self);
    self->unk00 = &DAT_142f041a0;
    return self;
}
}   // namespace f4m_1423ab570

// @f4 0x1423ab5a0
namespace f4m_1423ab5a0 {
extern unsigned char DAT_142f04200[];

struct Object
{
    unsigned char* unknown000;
    uint8_t unknown008[0x48];
    const char* none;
    const char* pixel;
    const char* subpixel;
};

void FUN_14205f840(Object* object);

Object* FUN_1423ab5a0(Object* object)
{
    FUN_14205f840(object);
    object->unknown000 = DAT_142f04200;
    object->none = "none";
    object->pixel = "pixel";
    object->subpixel = "subpixel";
    return object;
}
}   // namespace f4m_1423ab5a0

// @f4 0x1423ab630
namespace f4m_1423ab630 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04420[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab630();
};
// Base class constructor.
void FUN_142246e70(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab630()
{
    FUN_142246e70(this);
    vftable = DAT_142f04420;
    return this;
}
}   // namespace f4m_1423ab630

// @f4 0x1423ab660
namespace f4m_1423ab660 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f043a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab660();
};
// Base class constructor.
void FUN_142246ea0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab660()
{
    FUN_142246ea0(this);
    vftable = DAT_142f043a0;
    return this;
}
}   // namespace f4m_1423ab660

// @f4 0x1423ab690
namespace f4m_1423ab690 {
// The base-class constructor allocates and initialises the Scaleform ref-count object.
extern "C" void* FUN_142246ed0(void* object);

// The vtable installed on the fully constructed object.
extern "C" char DAT_142f042f0;

// Construct a Scaleform ref-counted object: delegate to its base constructor,
// then install the derived vtable and return the object pointer.
// src: reasoned name from the base ctor's Scaleform RefCountImplCore vtable and the vtable write.
void* ConstructScaleformRefCountObject(void* object)
{
    FUN_142246ed0(object);
    *(char**)object = &DAT_142f042f0;
    return object;
}
}   // namespace f4m_1423ab690

// @f4 0x1423ab6c0
namespace f4m_1423ab6c0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8 k8;
};
void FUN_1421236f0(void* apThis);

Object* FUN_1423ab6c0(Object* apThis)
{
	apThis->u0 = 2;
	FUN_1421236f0(&apThis->k8);
	return apThis;
}
}   // namespace f4m_1423ab6c0

// @f4 0x1423ab6f0
namespace f4m_1423ab6f0 {
extern void* DAT_142f044a0;

namespace Scaleform {
class StringLH {
public:
    StringLH();
    void* data;
};

namespace GFx {
namespace Text {
struct StyleHash {
    void* pTable;
    StyleHash() : pTable(0) {}
};

class StyleManager {
public:
    void* vtable;
    StyleHash styles;
    int state;
    int pad14;
    StringLH text;
    void* pad20;
    int flags;

    StyleManager();
};

// src: PDB 1.10.155
StyleManager::StyleManager()
    : vtable(&DAT_142f044a0)
    , styles()
    , state(2)
    , text()
    , flags(0)
{
}
}
}
}
}   // namespace f4m_1423ab6f0

// @f4 0x1423ab740
namespace f4m_1423ab740 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f045e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab740();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab740()
{
    FUN_142216d90(this);
    vftable = DAT_142f045e0;
    return this;
}
}   // namespace f4m_1423ab740

// @f4 0x1423ab770
namespace f4m_1423ab770 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab770();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab770()
{
    FUN_142216df0(this);
    vftable = DAT_142f04560;
    return this;
}
}   // namespace f4m_1423ab770

// @f4 0x1423ab7a0
namespace f4m_1423ab7a0 {
struct Member70
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	void** pVtable58;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	char pad6c[0x4];
	Member70 k70;
	volatile unsigned int u80;
};
void FUN_142216e20(Object* apThis);
extern void* DAT_142f044c0[];
extern void* DAT_142f044a0[];
void FUN_1421236f0(void* apThis);

Object* FUN_1423ab7a0(Object* apThis)
{
	FUN_142216e20(apThis);
	apThis->pVtable = DAT_142f044c0;
	apThis->pVtable58 = DAT_142f044a0;
	apThis->u60 = 0;
	apThis->u68 = 2;
	FUN_1421236f0(&apThis->k70);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_1423ab7a0

// @f4 0x1423ab7f0
namespace f4m_1423ab7f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f048e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab7f0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab7f0()
{
    FUN_142166e80(this);
    vftable = DAT_142f048e0;
    return this;
}
}   // namespace f4m_1423ab7f0

// @f4 0x1423ab820
namespace f4m_1423ab820 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f04940[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142f04a08[];
extern void* DAT_142f04a10[];

Object* FUN_1423ab820(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f04940;
	apThis->pVtable50 = DAT_142f04a08;
	apThis->pVtable58 = DAT_142f04a10;
	return apThis;
}
}   // namespace f4m_1423ab820

// @f4 0x1423ab860
namespace f4m_1423ab860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab860();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab860()
{
    FUN_142166e80(this);
    vftable = DAT_142f04a20;
    return this;
}
}   // namespace f4m_1423ab860

// @f4 0x1423ab890
namespace f4m_1423ab890 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
};
extern void* DAT_142f04a80[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142f04b48[];
extern void* DAT_142c9d0e8[];
extern void* DAT_142f04b4c[];

Object* FUN_1423ab890(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f04a80;
	apThis->pVtable50 = DAT_142f04b48;
	apThis->pVtable58 = DAT_142c9d0e8;
	apThis->pVtable60 = DAT_142f04b4c;
	return apThis;
}
}   // namespace f4m_1423ab890

// @f4 0x1423ab8e0
namespace f4m_1423ab8e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04ca0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab8e0();
};
// Base class constructor.
void FUN_1422474f0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab8e0()
{
    FUN_1422474f0(this);
    vftable = DAT_142f04ca0;
    return this;
}
}   // namespace f4m_1423ab8e0

// @f4 0x1423ab910
namespace f4m_1423ab910 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04c20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab910();
};
// Base class constructor.
void FUN_142247520(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab910()
{
    FUN_142247520(this);
    vftable = DAT_142f04c20;
    return this;
}
}   // namespace f4m_1423ab910

// @f4 0x1423ab940
namespace f4m_1423ab940 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04b70[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab940();
};
// Base class constructor.
void FUN_142247550(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab940()
{
    FUN_142247550(this);
    vftable = DAT_142f04b70;
    return this;
}
}   // namespace f4m_1423ab940

// @f4 0x1423ab970
namespace f4m_1423ab970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f050d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab970();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab970()
{
    FUN_142166e80(this);
    vftable = DAT_142f050d0;
    return this;
}
}   // namespace f4m_1423ab970

// @f4 0x1423ab9a0
namespace f4m_1423ab9a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f05130[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142d149a8[];
extern void* DAT_142c969bc[];
extern void* DAT_142c9c200[];
extern void* DAT_142c969c4[];

Object* FUN_1423ab9a0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f05130;
	apThis->pVtable50 = DAT_142d149a8;
	apThis->pVtable58 = DAT_142c969bc;
	apThis->pVtable60 = DAT_142c9c200;
	apThis->pVtable68 = DAT_142c969c4;
	return apThis;
}
}   // namespace f4m_1423ab9a0

// @f4 0x1423ab9f0
namespace f4m_1423ab9f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05200[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423ab9f0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423ab9f0()
{
    FUN_142166e80(this);
    vftable = DAT_142f05200;
    return this;
}
}   // namespace f4m_1423ab9f0

// @f4 0x1423aba20
namespace f4m_1423aba20 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f05260[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142ca0560[];
extern void* DAT_142df60b4[];

Object* FUN_1423aba20(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f05260;
	apThis->pVtable50 = DAT_142ca0560;
	apThis->pVtable58 = DAT_142df60b4;
	return apThis;
}
}   // namespace f4m_1423aba20

// @f4 0x1423aba60
namespace f4m_1423aba60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04760[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423aba60();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423aba60()
{
    FUN_142166e80(this);
    vftable = DAT_142f04760;
    return this;
}
}   // namespace f4m_1423aba60

// @f4 0x1423aba90
namespace f4m_1423aba90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f046e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423aba90();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423aba90()
{
    FUN_142166ee0(this);
    vftable = DAT_142f046e0;
    return this;
}
}   // namespace f4m_1423aba90

// @f4 0x1423abdc0
namespace f4m_1423abdc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05330[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abdc0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abdc0()
{
    FUN_142166e80(this);
    vftable = DAT_142f05330;
    return this;
}
}   // namespace f4m_1423abdc0

// @f4 0x1423abdf0
namespace f4m_1423abdf0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f05390[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142d149a8[];
extern void* DAT_142f048d0[];
extern void* DAT_142c969bc[];
extern void* DAT_142c969c4[];

Object* FUN_1423abdf0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f05390;
	apThis->pVtable50 = DAT_142d149a8;
	apThis->pVtable58 = DAT_142f048d0;
	apThis->pVtable60 = DAT_142c969bc;
	apThis->pVtable68 = DAT_142c969c4;
	return apThis;
}
}   // namespace f4m_1423abdf0

// @f4 0x1423abe40
namespace f4m_1423abe40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04e20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abe40();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abe40()
{
    FUN_142166e80(this);
    vftable = DAT_142f04e20;
    return this;
}
}   // namespace f4m_1423abe40

// @f4 0x1423abe70
namespace f4m_1423abe70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04da0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abe70();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abe70()
{
    FUN_142166ee0(this);
    vftable = DAT_142f04da0;
    return this;
}
}   // namespace f4m_1423abe70

// @f4 0x1423abea0
namespace f4m_1423abea0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};
extern void* DAT_142f04d00[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423abea0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f04d00;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace f4m_1423abea0

// @f4 0x1423abee0
namespace f4m_1423abee0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05460[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abee0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abee0()
{
    FUN_142166e80(this);
    vftable = DAT_142f05460;
    return this;
}
}   // namespace f4m_1423abee0

// @f4 0x1423abf10
namespace f4m_1423abf10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f054c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abf10();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abf10()
{
    FUN_14205f840(this);
    vftable = DAT_142f054c0;
    return this;
}
}   // namespace f4m_1423abf10

// @f4 0x1423abf40
namespace f4m_1423abf40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f056b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abf40();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abf40()
{
    FUN_142166e80(this);
    vftable = DAT_142f056b0;
    return this;
}
}   // namespace f4m_1423abf40

// @f4 0x1423abf70
namespace f4m_1423abf70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05630[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423abf70();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423abf70()
{
    FUN_142166ee0(this);
    vftable = DAT_142f05630;
    return this;
}
}   // namespace f4m_1423abf70

// @f4 0x1423abfa0
namespace f4m_1423abfa0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
void FUN_142166f40(Object* apThis);
extern void* DAT_142f05590[];
void FUN_1422fe140(void* apThis);

Object* FUN_1423abfa0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f05590;
	FUN_1422fe140(&apThis->k40);
	return apThis;
}
}   // namespace f4m_1423abfa0
