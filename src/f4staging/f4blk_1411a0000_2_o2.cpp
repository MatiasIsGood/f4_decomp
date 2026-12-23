// src/f4staging/f4blk_1411a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411a2110
namespace f4m_1411a2110 {
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT  // src: PDB 1.10.155
// Constructor: builds the base search, resets both policies and lets the
// request set the search up.

extern const unsigned char DAT_142d77448[];  // vtable of the search
extern void FUN_1411e6950(void* apSearch, void* apBuilder, const void* arspRequest);
extern void FUN_14119bc90(void* apPolicy, void* apSearch);
extern void FUN_1411ecd60(void* apPolicy, void* apSearch);

struct CombatNavmeshSearchT;
struct CombatPathBuilder;      // src: PDB 1.10.155
struct CombatPathingRequest;   // src: PDB 1.10.155

struct CombatPathingRequest  // src: PDB 1.10.155
{
  virtual ~CombatPathingRequest();
  virtual unsigned int GetType();
  virtual void CopyTo(void* apTarget);
  virtual void Write(void* apWriter);
  virtual void Read(void* apReader);
  virtual void CheckValid();
  virtual void PrintDebugText(void* apText);
  virtual bool UpdateRequest();
  virtual bool SetupSearch(CombatNavmeshSearchT* apSearch);
};

struct NodeArrayT : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct EdgeArrayT : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct AStarSearchBase
{
  const void* __vftable;  // 00
  char unk008[0x160];     // 08
};

struct CombatNavmeshSearch : AStarSearchBase  // src: PDB 1.10.155
{
  CombatPathBuilder* pBuilder;      // 168
  CombatPathingRequest* spRequest;  // 170
  NodeArrayT NodeArray;             // 178
  EdgeArrayT LinkArray;             // 190
  NodeArrayT WaypointArray;         // 1a8
  const void* pAlternateGoalNode;   // 1c0
  int eState;                       // 1c8
};

struct CombatPathingGoalPolicy  // src: PDB 1.10.155
{
  void* pSearch;  // 00
};

struct CombatPathingGoalPolicySearchWander : CombatPathingGoalPolicy  // src: PDB 1.10.155
{
  unsigned int hActor;         // 08
  void* spLOSGridMap;          // 10
  float WanderLocation[3];     // 18
  int unk24;                   // 24
  void* spLOSMap;              // 28
};

struct CombatPathingSearchPolicy  // src: PDB 1.10.155
{
  void* pSearch;  // 00
};

struct CombatPathingSearchPolicyStandard : CombatPathingSearchPolicy  // src: PDB 1.10.155
{
  void* pRequest;         // 08
  bool bBackwardSearch;   // 10
  bool bLargeActor;       // 11
  bool bCanWalk;          // 12
  bool bCanSwim;          // 13
  bool bCanFloat;         // 14
};

struct CombatNavmeshSearchT : CombatNavmeshSearch
{
  CombatPathingGoalPolicySearchWander GoalPolicy;  // 1d0
  CombatPathingSearchPolicyStandard SearchPolicy;  // 200

  CombatNavmeshSearchT* FUN_1411a2110(CombatPathBuilder* apBuilder, const void* arspRequest);
};

CombatNavmeshSearchT* CombatNavmeshSearchT::FUN_1411a2110(CombatPathBuilder* apBuilder,
                                                          const void* arspRequest)
{
  FUN_1411e6950(this, apBuilder, arspRequest);

  CombatPathingSearchPolicyStandard* pPolicy = &this->SearchPolicy;

  this->GoalPolicy.pSearch = nullptr;
  this->GoalPolicy.hActor = 0;
  this->GoalPolicy.spLOSGridMap = nullptr;
  this->GoalPolicy.spLOSMap = nullptr;

  pPolicy->pSearch = nullptr;
  pPolicy->pRequest = nullptr;
  pPolicy->bBackwardSearch = false;
  pPolicy->bLargeActor = false;
  pPolicy->bCanWalk = true;
  pPolicy->bCanSwim = false;
  pPolicy->bCanFloat = false;

  CombatPathingRequest* pPtr = this->spRequest;
  this->__vftable = (const void*)DAT_142d77448;
  if (!pPtr->SetupSearch(this))
    this->eState = 2;

  FUN_14119bc90(&this->GoalPolicy, this);
  FUN_1411ecd60(pPolicy, this);
  return this;
}
}   // namespace f4m_1411a2110

// @f4 0x1411a21c0
namespace f4m_1411a21c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d77628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a21c0();
};
// Base class constructor.
void FUN_1411a1cf0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a21c0()
{
    FUN_1411a1cf0(this);
    vftable = DAT_142d77628;
    return this;
}
}   // namespace f4m_1411a21c0

// @f4 0x1411a21f0
namespace f4m_1411a21f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d773e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a21f0();
};
// Base class constructor.
void FUN_1411a1eb0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a21f0()
{
    FUN_1411a1eb0(this);
    vftable = DAT_142d773e8;
    return this;
}
}   // namespace f4m_1411a21f0

// @f4 0x1411a2220
namespace f4m_1411a2220 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d77508[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a2220();
};
// Base class constructor.
void FUN_1411a2050(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a2220()
{
    FUN_1411a2050(this);
    vftable = DAT_142d77508;
    return this;
}
}   // namespace f4m_1411a2220

// @f4 0x1411a2250
namespace f4m_1411a2250 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d772e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a2250();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a2250()
{
    FUN_1411e6330(this);
    vftable = DAT_142d772e8;
    return this;
}
}   // namespace f4m_1411a2250

// @f4 0x1411a2280
namespace f4m_1411a2280 {
// The vftable installed into the object at construction.  src: RTTI -
// ??_7?$CombatPathBuilderT@VCombatPathBuilderOpen@@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@6B@
// (the executable's symbol map binds that vftable to 0x142d77268).
extern "C" char DAT_142d77268[];

// Base constructor, bound by its address in the executable's symbol map.
extern "C" void FUN_1411e6330(void* self);

// Constructor of the CombatPathBuilderT specialization: run the engine base
// constructor, then install this specialization's own vftable.
void* FUN_1411a2280(void* self)
{
    FUN_1411e6330(self);
    *(void**)self = &DAT_142d77268;
    return self;
}
}   // namespace f4m_1411a2280

// @f4 0x1411a22b0
namespace f4m_1411a22b0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d772a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411a22b0();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411a22b0()
{
    FUN_1411e6330(this);
    vftable = DAT_142d772a8;
    return this;
}
}   // namespace f4m_1411a22b0

// @f4 0x1411a2370
namespace f4m_1411a2370 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_1411a2370(uint64_t arg1, uint64_t arg2)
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
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value341 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value341;
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value511;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value591;
    const uint16_t value671 = *reinterpret_cast<const uint16_t*>(arg2 + 0x28);
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = static_cast<uint16_t>(static_cast<uint32_t>(value671));
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value751;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value811;
    const uint32_t value871 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value871;
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value931;
    const uint64_t value991 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value991;
    const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = value1071;
    const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = value1151;
    return arg1;
}
}   // namespace f4m_1411a2370

// @f4 0x1411a23f0
namespace f4m_1411a23f0 {
struct RefCounted_1411a23f0
{
    void* m_vtable;          
    long m_refCount;         
};

struct Source_1411a23f0
{
    uint64_t unk00;          
    RefCounted_1411a23f0* ref;    
    uint64_t unk10;          
    uint64_t unk18;          
    uint16_t unk20;          
    uint16_t unk22_pad;      
    uint32_t unk24_pad;      
    uint32_t unk28;          
    uint32_t unk2c;          
    uint32_t unk30;          
    uint32_t unk34;          
    uint32_t unk38;          
    uint32_t unk3c;          
    uint32_t unk40;          
};

struct Extra_1411a23f0
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
};

struct Dest_1411a23f0
{
    uint64_t unk00;          
    uint64_t unk08;          
    RefCounted_1411a23f0* ref;    
    uint64_t unk18;          
    uint64_t unk20;          
    uint16_t unk28;          
    uint16_t unk2a_pad;      
    uint32_t unk2c_pad;      
    uint32_t unk30;          
    uint32_t unk34;          
    uint32_t unk38;          
    uint32_t unk3c;          
    uint32_t unk40;          
    uint64_t unk48;          
    uint64_t unk50;          
    uint64_t unk58;          
};

Dest_1411a23f0* FUN_1411a23f0(Dest_1411a23f0* dest, const Source_1411a23f0* src, const Extra_1411a23f0* extra)
{
    dest->unk00 = 0;
    dest->unk08 = src->unk00;
    dest->ref = src->ref;

    RefCounted_1411a23f0* ref = src->ref;
    if (ref != 0)
        _InterlockedIncrement(&ref->m_refCount);
    dest->ref = ref;

    dest->unk18 = src->unk10;
    dest->unk20 = src->unk18;
    dest->unk28 = src->unk20;
    dest->unk30 = src->unk28;
    dest->unk34 = src->unk2c;
    dest->unk38 = src->unk30;
    dest->unk40 = src->unk38;

    dest->unk48 = extra->unk00;
    dest->unk50 = extra->unk08;
    dest->unk58 = extra->unk10;
    return dest;
}
}   // namespace f4m_1411a23f0

// @f4 0x1411a2470
namespace f4m_1411a2470 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	char pad20[0x28];
	volatile unsigned __int64 u48;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned char u5c;
};


Object* FUN_1411a2470(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u5c = 0;
	apThis->u58 = 0x10000;
	return apThis;
}
}   // namespace f4m_1411a2470

// @f4 0x1411a24a0
namespace f4m_1411a24a0 {
// Refcounted pointee: its intrusive refcount sits at offset +8.
struct RefTarget8 {
    void* unk00;
    volatile long refCount;
};

// The sub-object at +0x08, copied by its own constructor.  // src: layout from the call at +0x2a
struct SubObject {
    uint8_t opaque[0x50];
};

// src: layout recovered from the field offsets in the constructor
struct Owner {
    RefTarget8* first;      // +0x00
    SubObject sub;          // +0x08 .. +0x57
    uint64_t field58;       // +0x58
    uint64_t field60;       // +0x60
    uint64_t field68;       // +0x68
};

extern "C" void FUN_1411a3c10(SubObject* dst, const SubObject* src);

extern "C" Owner* FUN_1411a24a0(Owner* self, const Owner* other)
{
    RefTarget8* first = other->first;
    self->first = first;
    first = other->first;
    if (first)
        _InterlockedIncrement(&first->refCount);

    FUN_1411a3c10(&self->sub, &other->sub);

    self->field58 = other->field58;
    self->field60 = other->field60;
    self->field68 = other->field68;
    return self;
}
}   // namespace f4m_1411a24a0

// @f4 0x1411a2500
namespace f4m_1411a2500 {
struct Object;
struct Arg2;

struct Member8_Object
{
	char data[0x50];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void FUN_1411a3c10(void*);

Object* FUN_1411a2500(Object* apThis, void*, Arg2* apArg2)
{
	apThis->u0 = 0;
	FUN_1411a3c10(&apThis->k8);
	apThis->u58 = apArg2->u0;
	apThis->u60 = apArg2->u8;
	apThis->u68 = apArg2->u10;
	return apThis;
}
}   // namespace f4m_1411a2500

// @f4 0x1411a2550
namespace f4m_1411a2550 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1411a2550 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1411a2550() throw() {}
};

class Object_1411a2550
{
public:
    Object_1411a2550() throw();

    uint64_t first;             // 0x00
    uint64_t second;            // 0x08
    uint32_t third;             // 0x10
    uint64_t fourth;            // 0x18
    BSTArray_1411a2550<void*> items;    // 0x20
    char pad38[0x50 - 0x38];
    uint64_t a;                 // 0x50
    uint64_t b;                 // 0x58
    uint64_t c;                 // 0x60
    uint16_t low;               // 0x68
    uint16_t high;              // 0x6a
    uint8_t flag;               // 0x6c
};

Object_1411a2550::Object_1411a2550()
    : first(0), second(0), third(0), fourth(0), a(0), b(0), c(0), low(0), high(1), flag(0)
{
}
}   // namespace f4m_1411a2550

// @f4 0x1411a25b0
namespace f4m_1411a25b0 {
// A reference-counted object whose counter follows the vftable.
struct CountedAt8 {
    void* vftable;          // +0x00
    long refCount;          // +0x08
};

// A reference-counted object whose counter sits deep in the structure.
struct CountedAt80 {
    uint64_t header[16];    // +0x00 .. +0x7F
    long refCount;          // +0x80
};

// A reference-counted object with a shorter header before its counter.
struct CountedAt70 {
    uint64_t header[14];    // +0x00 .. +0x6F
    long refCount;          // +0x70
};

// The record this routine copies.  The three owned pointers each carry a
// separate reference that has to be retained by the destination.
struct CopyRecord {
    CountedAt8* first;      // +0x00
    void* auxiliary;        // +0x08
    uint32_t flags;         // +0x10
    CountedAt80* second;    // +0x18
    uint32_t field20;       // +0x20
    uint32_t field24;       // +0x24
    uint32_t field28;       // +0x28
    CountedAt70* third;     // +0x30
    uint64_t field38;       // +0x38
    uint64_t field40;       // +0x40
    uint64_t field48;       // +0x48
};

// Copy-assigns a record, retaining each of the referenced objects.
CopyRecord* FUN_1411a25b0(CopyRecord* self, const CopyRecord* source)
{
    self->first = source->first;
    CountedAt8* firstRef = source->first;
    if (firstRef)
        _InterlockedIncrement(&firstRef->refCount);

    self->auxiliary = source->auxiliary;
    self->flags = source->flags;

    self->second = source->second;
    CountedAt80* secondRef = source->second;
    if (secondRef)
        _InterlockedIncrement(&secondRef->refCount);

    self->field20 = source->field20;
    self->field24 = source->field24;
    self->field28 = source->field28;

    self->third = source->third;
    CountedAt70* thirdRef = source->third;
    if (thirdRef)
        _InterlockedIncrement(&thirdRef->refCount);

    self->field38 = source->field38;
    self->field40 = source->field40;
    self->field48 = source->field48;

    return self;
}
}   // namespace f4m_1411a25b0

// @f4 0x1411a2630
namespace f4m_1411a2630 {
// Objects counted at +0x80 and +0x70.
struct CountedA1411a2630 {
    char pad00[0x80];
    long refCount;  // 80
};
struct CountedB1411a2630 {
    char pad00[0x70];
    long refCount;  // 70
};

// Smart pointers (copying takes a reference).
struct PointerA1411a2630 {
    PointerA1411a2630(const PointerA1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedA1411a2630* object;
};
struct PointerB1411a2630 {
    PointerB1411a2630(const PointerB1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedB1411a2630* object;
};

struct Record1411a2630 {
    uint64_t id;          // 00
    uint32_t kind;        // 08
    PointerA1411a2630 a;  // 10
    uint32_t values[3];   // 18
    PointerB1411a2630 b;  // 28
};

struct Extra1411a2630 {
    uint64_t data[3];
};

// A queued node: link, record, extra data.
struct Node1411a2630 {
    Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra);

    Node1411a2630* next;     // 00
    Record1411a2630 record;  // 08
    Extra1411a2630 extra;    // 38
};

// FUN_1411a2630 - constructor: an unlinked node holding copies of `record` and `extra`.
Node1411a2630::Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra)
    : next(NULL), record(record), extra(extra)
{
}
}   // namespace f4m_1411a2630

// @f4 0x1411a26a0
namespace f4m_1411a26a0 {
struct Object
{
	volatile unsigned __int64 u0;
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	char pad14[0x4];
	volatile unsigned __int64 u18;
	char pad20[0x10];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
	volatile unsigned char u4c;
};


Object* FUN_1411a26a0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u4c = 0;
	apThis->u48 = 0x10000;
	return apThis;
}
}   // namespace f4m_1411a26a0

// @f4 0x1411a26d0
namespace f4m_1411a26d0 {
// The destination point a path request is built from.  src: reasoned name
struct CombatPathDestinationLocation {
    int32_t x;          // 0x00
    int32_t y;          // 0x04
    int32_t z;          // 0x08
    int32_t unknown0c;  // 0x0c
    uint64_t target;    // 0x10
    int32_t radius;     // 0x18
};

// A combat path object up to its destination fields.  src: RTTI
// (??_7?$CombatPathT@...CombatPathingGoalPolicyInvestigateLocation...@@6B@)
struct CombatPathGeneric {
    void* vtable;                  // 0x000
    unsigned char base[0xc8];      // 0x008  engine base classes, not modelled yet
    unsigned char sharedPath[0x60];// 0x0d0  CombatSharedPathT<CombatCoveredPath>
    int32_t destinationX;          // 0x130
    int32_t destinationY;          // 0x134
    int32_t destinationZ;          // 0x138
    int32_t destinationPad;        // 0x13c
    uint64_t destinationTarget;    // 0x140
    int32_t destinationRadius;     // 0x148
};

extern "C" unsigned char DAT_142d76968[];
extern "C" void FUN_140860220(CombatPathGeneric* path, void* request, void* start, const CombatPathDestinationLocation* destination);
extern "C" void FUN_1411a2370(void* sharedPath, void* goal);

// Builds a combat path towards an investigated location.  src: RTTI
CombatPathGeneric* CombatPath_InvestigateLocation_ctor(CombatPathGeneric* path, void* request,
                                                       void* goal, const CombatPathDestinationLocation* destination,
                                                       void* start)
{
    FUN_140860220(path, request, start, destination);
    FUN_1411a2370(path->sharedPath, goal);
    path->destinationX = destination->x;
    path->destinationY = destination->y;
    path->destinationZ = destination->z;
    path->destinationTarget = destination->target;
    path->destinationRadius = destination->radius;
    path->vtable = DAT_142d76968;
    return path;
}
}   // namespace f4m_1411a26d0

// @f4 0x1411a2750
namespace f4m_1411a2750 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0xc8];
    void* __restrict md0;
    void* __restrict md8;
    void* __restrict me0;
    void* me8;
    uint8_t padf0[0x28];
    void* m118;
    void* __restrict m120;
    int m128;
    unsigned char m12c;
    uint8_t pad12d[0x3];
    float m130;
    float m134;
    float m138;
    uint8_t pad13c[0x4];
    void* m140;
    float m148;
    void* FUN_1411a2750();
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern unsigned char DAT_142d76968[];
void FUN_1408602c0(void*);

void* Object::FUN_1411a2750()
{
    FUN_1408602c0(this);
    this->md0 = 0;
    this->md8 = 0;
    this->me0 = 0;
    this->me8 = 0;
    this->m118 = 0;
    this->m120 = 0;
    this->m12c = 0;
    this->m128 = 0x10000;
    (&this->m130)[0] = DAT_145c08da0;
    this->m134 = DAT_145c08da4;
    this->m138 = DAT_145c08da8;
    this->m140 = 0;
    (&this->m148)[0] = DAT_142d79a04;
    this->m0 = DAT_142d76968;
    return this;
}
}   // namespace f4m_1411a2750

// @f4 0x1411a2800
namespace f4m_1411a2800 {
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
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411a2800

// @f4 0x1411a2910
namespace f4m_1411a2910 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc8];
	Memberd0_Object kd0;
};

extern void* DAT_142d764c8[];
void FUN_140860220(Object*, unsigned __int64, unsigned __int64);
void FUN_1411a25b0(void*, unsigned __int64);

Object* FUN_1411a2910(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, void*, unsigned __int64 auiArg4)
{
	FUN_140860220(apThis, auiArg1, auiArg4);
	FUN_1411a25b0(&apThis->kd0, auiArg2);
	apThis->pVtable = DAT_142d764c8;
	return apThis;
}
}   // namespace f4m_1411a2910

// @f4 0x1411a2960
namespace f4m_1411a2960 {
// The combined path's vtable.  src: RTTI
extern void* DAT_142d764c8[];

// The path base class.  src: RTTI (CombatPathT first argument)
struct PathBase_1411a2960;
void FUN_1408602c0(PathBase_1411a2960* path) throw();

struct PathBase_1411a2960 {
    void** vtable;
    char unknown008[0xc8];

    PathBase_1411a2960() { FUN_1408602c0(this); }
};

// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown020[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<...>
struct CombatPath_1411a2960 : PathBase_1411a2960 {
    CombatPathRequestPart request;

    CombatPath_1411a2960();
};

// Constructs the path: the base, then a cleared request.
CombatPath_1411a2960::CombatPath_1411a2960()
{
    vtable = DAT_142d764c8;
}
}   // namespace f4m_1411a2960

// @f4 0x1411a29d0
namespace f4m_1411a29d0 {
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_1411a29d0

// @f4 0x1411a2a50
namespace f4m_1411a2a50 {
extern "C" void FUN_1408603e0(void* self);
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" float DAT_142d79a04;
extern "C" void* DAT_142d76868;

struct Cls_1411a2a50 {
    void* vftable;
    uint8_t unk08[0x90];
    void* unk98;
    void* unk_a0;
    void* unk_a8;
    void* unk_b0;
    uint8_t unk_b8[0x28];
    void* unk_e0;
    void* unk_e8;
    uint32_t unk_f0;
    uint8_t unk_f4;
    uint8_t unk_f5[3];
    float unk_f8;
    float unk_fc;
    float unk_100;
    uint8_t unk_104[4];
    void* unk_108;
    float unk_110;
};

extern "C" Cls_1411a2a50* FUN_1411a2a50(Cls_1411a2a50* self)
{
    FUN_1408603e0(self);
    self->unk98 = nullptr;
    self->unk_a0 = nullptr;
    self->unk_a8 = nullptr;
    self->unk_b0 = nullptr;
    self->unk_e0 = nullptr;
    self->unk_e8 = nullptr;
    self->unk_f4 = 0;
    self->unk_f0 = 0x10000;
    self->unk_f8 = DAT_145c08da0;
    self->unk_fc = DAT_145c08da4;
    self->unk_100 = DAT_145c08da8;
    self->unk_108 = nullptr;
    self->unk_110 = DAT_142d79a04;
    (&self->vftable)[0] = &DAT_142d76868;
    return self;
}
}   // namespace f4m_1411a2a50

// @f4 0x1411a2b00
namespace f4m_1411a2b00 {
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411a2b00

// @f4 0x1411a2c10
namespace f4m_1411a2c10 {
// Class and template names from RTTI (the vtable this constructor stores).
class CombatPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathingGoalPolicySearchWander
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
};

class CombatPathDestinationNone
{
};

class CombatPathBase_FUN_140860350
{
public:
	CombatPathBase_FUN_140860350(void* a, void* d) throw();
	virtual void v0();
	char pad08[0x98 - 8];
};

struct CombatPathMember_FUN_1411a25b0
{
	CombatPathMember_FUN_1411a25b0(void* b) throw();
	char data[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_FUN_140860350, public CombatPathMember_FUN_1411a25b0
{
public:
	CombatPathT(void* a, void* b, void* c, void* d);
	virtual void v0();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> WanderPath_1411a2c10;

template <>
WanderPath_1411a2c10::CombatPathT(void* a, void* b, void* c, void* d)
    : CombatPathBase_FUN_140860350(a, d), CombatPathMember_FUN_1411a25b0(b)
{
}
}   // namespace f4m_1411a2c10

// @f4 0x1411a2c60
namespace f4m_1411a2c60 {
// The combined path's vtable.  src: RTTI
extern void* DAT_142d763c8[];

// The path base class.  src: RTTI (CombatPathT first argument)
struct PathBase_1411a2c60;
void FUN_1408603e0(PathBase_1411a2c60* path) throw();

struct PathBase_1411a2c60 {
    void** vtable;
    char unknown008[0x90];

    PathBase_1411a2c60() { FUN_1408603e0(this); }
};

// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown020[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<...>
struct CombatPath_1411a2c60 : PathBase_1411a2c60 {
    CombatPathRequestPart request;

    CombatPath_1411a2c60();
};

// Constructs the path: the base, then a cleared request.
CombatPath_1411a2c60::CombatPath_1411a2c60()
{
    vtable = DAT_142d763c8;
}
}   // namespace f4m_1411a2c60

// @f4 0x1411a2cd0
namespace f4m_1411a2cd0 {
// Where a path should end.
class Destination
{
public:
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    uint64_t field_10;
    int32_t field_18;
};

// The request object the path owns.
struct PathRequest
{
    uint8_t storage[0x60];
};

// A path object: the shared part, the request it owns and a copy of the destination.
struct PathObject
{
    void* vtable;
    uint8_t shared[0x70];
    PathRequest request;
    Destination destination;
};

void FUN_1408ab4a0(PathObject* path, void* source, void* context, const Destination& destination);
void FUN_1411a2370(PathRequest* request, void* owner);

// Vtable of the derived path class.
extern char DAT_142d76768;

PathObject* FUN_1411a2cd0(PathObject* path, void* source, void* owner, const Destination& destination,
                          void* context)
{
    FUN_1408ab4a0(path, source, context, destination);
    FUN_1411a2370(&path->request, owner);
    path->destination.field_00 = destination.field_00;
    path->destination.field_04 = destination.field_04;
    path->destination.field_08 = destination.field_08;
    path->destination.field_10 = destination.field_10;
    path->destination.field_18 = destination.field_18;
    path->vtable = &DAT_142d76768;
    return path;
}
}   // namespace f4m_1411a2cd0

// @f4 0x1411a2d50
namespace f4m_1411a2d50 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    CombatPathingGoalPolicyInvestigateLocation() : m0(0), m8(0) {}
    void* m0;
    void* m8;
    char pad10[0x28];
};
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unkA(0), unkB(0) {}
    void* unk00;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x1411a2d50
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_1411a2d50

// @f4 0x1411a2e00
namespace f4m_1411a2e00 {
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
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411a2e00

// @f4 0x1411a2f10
namespace f4m_1411a2f10 {
struct Object;

struct Member78_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x70];
	Member78_Object k78;
};

extern void* DAT_142d762c8[];
void FUN_1408ab4a0(Object*, unsigned __int64, unsigned __int64);
void FUN_1411a25b0(void*, unsigned __int64);

Object* FUN_1411a2f10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, void*, unsigned __int64 auiArg4)
{
	FUN_1408ab4a0(apThis, auiArg1, auiArg4);
	FUN_1411a25b0(&apThis->k78, auiArg2);
	apThis->pVtable = DAT_142d762c8;
	return apThis;
}
}   // namespace f4m_1411a2f10

// @f4 0x1411a2f50
namespace f4m_1411a2f50 {
// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> vtable.  src: RTTI
extern void* DAT_142d762c8[];

// src: RTTI CombatCoveredPath
struct CombatCoveredPathBase;
void FUN_1408ab420(CombatCoveredPathBase* path) throw();

struct CombatCoveredPathBase {
    void** vtable;
    char unknown008[0x70];

    CombatCoveredPathBase() { FUN_1408ab420(this); }
};



// A list header of the request.  src: reasoned name
struct RequestList {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    void* unknown018;

    RequestList() : unknown000(0), unknown008(0), unknown010(0), unknown018(0) {}
};

// The search state of the request.  src: reasoned name
struct RequestSearch {
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    bool unknown01c;

    RequestSearch() : unknown000(0), unknown008(0), unknown010(0), unknown018(0x10000), unknown01c(false) {}
};

// The path request half of the combined path.  src: RTTI CombatPathRequestGeneric
struct CombatPathRequestPart {
    RequestList list;
    char unknown098[0x10];
    RequestSearch search;
};

// src: RTTI CombatPathT<CombatCoveredPath, ..., CombatPathDestinationNone>
struct CombatCoveredWanderPath : CombatCoveredPathBase {
    CombatPathRequestPart request;

    CombatCoveredWanderPath();
};

// Constructs the path: the covered-path base, then a cleared request.
CombatCoveredWanderPath::CombatCoveredWanderPath()
{
    vtable = DAT_142d762c8;
}
}   // namespace f4m_1411a2f50

// @f4 0x1411a2fb0
namespace f4m_1411a2fb0 {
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
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_1411a2fb0
