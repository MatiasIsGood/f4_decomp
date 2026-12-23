// src/f4staging/f4blk_141010000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x141018010
namespace f4m_141018010 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141018010Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, Unknown141018010Functor& functor, uint32_t count, uint32_t itemSize);

// A 12-byte item: three 32-bit values.
struct Unknown141018010Item {
    float x;
    float y;
    float z;
};

static const uint32_t kUnknown141018010ItemSize = 0xc;

// A position in a BSTArray.
template <class T>
class Unknown141018010Iterator {
public:
    explicit Unknown141018010Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141018010Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141018010Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 12-byte items on the heap allocator.
class Unknown141018010 {
public:
    Unknown141018010(const Unknown141018010& other);

    Unknown141018010Item* Data() const { return static_cast<Unknown141018010Item*>(allocator.data); }

    Unknown141018010Iterator<const Unknown141018010Item> begin() const
    {
        const Unknown141018010Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown141018010Iterator<const Unknown141018010Item>(first);
    }
    Unknown141018010Iterator<const Unknown141018010Item> end() const
    {
        const Unknown141018010Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown141018010Iterator<const Unknown141018010Item>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown141018010Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, kUnknown141018010ItemSize);
        functor.vtable = DAT_142c496c8;
    }

    void Add(const Unknown141018010Item& item)
    {
        Unknown141018010Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown141018010ItemSize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown141018010Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the items of other.
Unknown141018010::Unknown141018010(const Unknown141018010& other)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Add(item);
    }
}
}   // namespace f4m_141018010

// @f4 0x141018240
namespace f4m_141018240 {
void FUN_141b10d00(void*);

void* FUN_141018240(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141018240

// @f4 0x141018270
namespace f4m_141018270 {
void FUN_141b10d00(void*);

void* FUN_141018270(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x88);
    return apArg1;
}
}   // namespace f4m_141018270

// @f4 0x1410182a0
namespace f4m_1410182a0 {
void FUN_141b10d00(void*);

void* FUN_1410182a0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x208);
    return apArg1;
}
}   // namespace f4m_1410182a0

// @f4 0x1410182d0
namespace f4m_1410182d0 {
void FUN_141b10d00(void* self) throw();

struct Object_1410182d0
{
    uint32_t flags;                 // 0x00
    char pad04[0x184];
    BSTArrayBase array;             // 0x188
};

Object_1410182d0* FUN_1410182d0(Object_1410182d0* self)
{
    self->flags = 0x80000000;
    FUN_141b10d00(&self->array);
    return self;
}
}   // namespace f4m_1410182d0

// @f4 0x141018300
namespace f4m_141018300 {
struct Member188
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x184];
	Member188 k188;
};
void FUN_141b10d00(void* apThis);

Object* FUN_141018300(Object* apThis)
{
	apThis->u0 = 0x80000000;
	FUN_141b10d00(&apThis->k188);
	return apThis;
}
}   // namespace f4m_141018300

// @f4 0x141018390
namespace f4m_141018390 {
extern void* DAT_142d5ad68[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void FUN_141001360(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* FUN_14088d9d0();  // the registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* FUN_141018390(CombatBlackboardKeyView_AITimeStamp* key)
{
    FUN_141001360(key);
    key->vtable = DAT_142d5ad68;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), key);
    DAT_146a8c9c0 = saved;
    return key;
}
}   // namespace f4m_141018390

// @f4 0x141018400
namespace f4m_141018400 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141001360(ConstructedObject* object);

extern const char DAT_142d5ad18;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141018400(ConstructedObject* object)
{
    FUN_141001360(object);
    object->vtable = &DAT_142d5ad18;
    return object;
}
}   // namespace f4m_141018400

// @f4 0x141018590
namespace f4m_141018590 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d5b378[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141018590();
};
// Base class constructor.
void FUN_141018430(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141018590()
{
    FUN_141018430(this);
    vftable = DAT_142d5b378;
    return this;
}
}   // namespace f4m_141018590

// @f4 0x1410185c0
namespace f4m_1410185c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d5b278[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410185c0();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410185c0()
{
    FUN_1411e6330(this);
    vftable = DAT_142d5b278;
    return this;
}
}   // namespace f4m_1410185c0

// @f4 0x141018630
namespace f4m_141018630 {
// Stand-in for the CombatPath base (src: RTTI); its constructor is FUN_1408602c0.
class CombatPathBase_FUN_1408602c0
{
public:
    CombatPathBase_FUN_1408602c0() throw();
    virtual ~CombatPathBase_FUN_1408602c0();

    char pad08[0xd0 - 0x8];
};

class CombatCoveredPath;
class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
template <class Path> class CombatSharedPathT;
template <class GoalPolicy, class SearchPolicy> class CombatPathRequestGeneric;

struct PathFields_141018630
{
    PathFields_141018630() throw() : f0(0), f1(0), f2(0), f3(0), f4(0), state(0), flag(0) {}
    void* f0;               // 0xd0
    void* f1;               // 0xd8
    void* f2;               // 0xe0
    void* f3;               // 0xe8
    void* f4;               // 0xf0
    uint32_t state;           // 0xf8
    uint8_t flag;           // 0xfc
};

class CombatPathData : public CombatPathBase_FUN_1408602c0
{
public:
    CombatPathData() throw() {}

    PathFields_141018630 fields;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT();
};

template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>,
            CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
            CombatPathDestinationNone>::CombatPathT() throw()
{
    fields.state = 0x10000;
}
}   // namespace f4m_141018630

// @f4 0x141018690
namespace f4m_141018690 {
class CombatPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathingGoalPolicyFindCover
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

class CombatPathBase_FUN_1408603e0
{
public:
    CombatPathBase_FUN_1408603e0() throw();
    virtual void Dummy0();

    char pad08[0x98 - 8];
};

class CombatPathData : public CombatPathBase_FUN_1408603e0
{
public:
    CombatPathData() throw() : unknown98(0), unknownA0(0), unknownA8(0), unknownB0(0), unknownB8(0), flagC4(0) {}

    void* unknown98;        // 0x98
    void* unknownA0;        // 0xa0
    void* unknownA8;        // 0xa8
    void* unknownB0;        // 0xb0
    void* unknownB8;        // 0xb8
    uint32_t flagsC0;       // 0xc0
    uint8_t flagC4;         // 0xc4
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw();

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FindCoverPath_141018690;

template <>
FindCoverPath_141018690::CombatPathT() throw()
{
    flagsC0 = 0x10000;
}
}   // namespace f4m_141018690

// @f4 0x1410186f0
namespace f4m_1410186f0 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
	unsigned char ua4;
};
void FUN_1408ab420(Object* apThis);
extern void* DAT_142d5af78[];

Object* FUN_1410186f0(Object* apThis)
{
	FUN_1408ab420(apThis);
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua4 = 0;
	apThis->ua0 = 0x10000;
	apThis->pVtable = DAT_142d5af78;
	return apThis;
}
}   // namespace f4m_1410186f0

// @f4 0x1410187c0
namespace f4m_1410187c0 {
extern uint8_t DAT_142d5add8[];
void FUN_1411ed6e0();

uint64_t * FUN_1410187c0(uint64_t *argument1,uint64_t *argument2,uint64_t *argument3)

{
  int64_t value1;
  
  FUN_1411ed6e0();
  *argument1 = (uint64_t)DAT_142d5add8;
  argument1[0x2d] = *argument2;
  argument1[0x2e] = argument2[1];
  value1 = argument2[1];
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  argument1[0x2e] = value1;
  argument1[0x2f] = *argument3;
  argument1[0x30] = argument3[1];
  argument1[0x31] = argument3[2];
  return argument1;
}
}   // namespace f4m_1410187c0

// @f4 0x141018850
namespace f4m_141018850 {
struct CoverCandidate;
struct SearchContext;
struct CoverPathingRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequestState;
    CoverCandidate* firstCandidate;
    CoverCandidate* lastCandidate;
    CoverCandidate* selectedCandidate;
    SearchContext* searchContext;
    uint32_t searchSettings;
    bool destinationReady;
};

extern const void* const DAT_142d5add8[];
void FUN_1411ed6e0(CoverPathingRequest* request);

CoverPathingRequest* FUN_141018850(CoverPathingRequest* request)
{
    FUN_1411ed6e0(request);
    request->dispatch = DAT_142d5add8;
    request->firstCandidate = 0;
    request->lastCandidate = 0;
    request->selectedCandidate = 0;
    request->searchContext = 0;
    bool& ready = request->destinationReady;
    ready = false;
    request->searchSettings = 0x10000;
    return request;
}
}   // namespace f4m_141018850

// @f4 0x1410189d0
namespace f4m_1410189d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1410189d0;
struct CombatCoverSearchData;
struct Object3_1410189d0;

struct Object_1410189d0
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
    unsigned char m2b; // +0x2b
    unsigned char m2c; // +0x2c
    unsigned char m2d; // +0x2d
    unsigned char m2e; // +0x2e
    unsigned char m2f; // +0x2f
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    Object3_1410189d0* m70; // +0x70
};

struct CombatCoverSearchData
{
    CombatCoverSearchData(Object_1410189d0* __that);
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
    unsigned char m2b; // +0x2b
    unsigned char m2c; // +0x2c
    unsigned char m2d; // +0x2d
    unsigned char m2e; // +0x2e
    unsigned char m2f; // +0x2f
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    void* m70; // +0x70
};

struct Object3_1410189d0
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141018010(void*, void*);

// src: PC_PDB_2019 0x1410189d0
CombatCoverSearchData::CombatCoverSearchData(Object_1410189d0* __that)
{
    this->m0 = __that->m0;
    this->m4 = __that->m4;
    this->m8 = __that->m8;
    this->m10 = __that->m10;
    this->m18 = __that->m18;
    this->m1c = __that->m1c;
    this->m20 = __that->m20;
    this->m24 = __that->m24;
    this->m28 = __that->m28;
    this->m29 = __that->m29;
    this->m2a = __that->m2a;
    this->m2b = __that->m2b;
    this->m2c = __that->m2c;
    this->m2d = __that->m2d;
    this->m2e = __that->m2e;
    this->m2f = __that->m2f;
    this->m30 = __that->m30;
    this->m34 = __that->m34;
    this->m38 = __that->m38;
    this->m3c = __that->m3c;
    this->m40 = __that->m40;
    this->m44 = __that->m44;
    this->m48 = __that->m48;
    this->m4c = __that->m4c;
    this->m50 = __that->m50;
    FUN_141018010(&this->m58, &__that->m58);
    this->m70 = __that->m70;
    void* value2 = __that->m70;
    if (__that->m70 != 0)
    {
        void* value = __that->m70;
        _InterlockedIncrement((long*)&__that->m70->m8);
        value2 = value;
    }
    this->m70 = value2;
}
}   // namespace f4m_1410189d0

// @f4 0x141018ac0
namespace f4m_141018ac0 {
extern "C" {
    void FUN_141b10fd0(void* p);
    void FUN_141b10d00(void* p);
    extern long DAT_145c08e70;
}

// src: RTTI — ??_7NiRefObject@@6B@ and ??_R0?AVNiRefObject@@@8 in the executable.
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() {}

    uint32_t refCount;
};

// src: RTTI — ??_7CombatCoverSearchDebugData@@6B@ and ??_R0?AVCombatCoverSearchDebugData@@@8.
class CombatCoverSearchDebugData : public NiRefObject {
public:
    CombatCoverSearchDebugData();
    virtual ~CombatCoverSearchDebugData() {}

    void* volatile m_first;
    void* volatile m_second;
    void* volatile m_third;
    unsigned char m_arrays[0x20];
};

CombatCoverSearchDebugData::CombatCoverSearchDebugData()
    : m_first(nullptr), m_second(nullptr), m_third(nullptr)
{
    unsigned char* p = m_arrays;
    FUN_141b10fd0(p);
    FUN_141b10d00(p + 0x10);
}
}   // namespace f4m_141018ac0

// @f4 0x141018ba0
namespace f4m_141018ba0 {
extern "C" void FUN_141b10d00(BSTArrayBase* pBase);

struct Object {
    uint32_t m_uField00;
    uint8_t m_pad04[0x204];
    BSTArrayBase m_kBase208;
    uint32_t m_uField20c;
    uint8_t m_ucField210;
    uint8_t m_ucField211;
};

Object* FUN_141018ba0(Object* self)
{
    self->m_uField00 = 0x80000000;
    FUN_141b10d00(&self->m_kBase208);
    self->m_ucField210 = 0xff;
    self->m_ucField211 = 0;
    return self;
}
}   // namespace f4m_141018ba0

// @f4 0x141018e80
namespace f4m_141018e80 {
// FUN_141018e80: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018e80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018e80 {
    void FUN_141018e80();

    SmallArrayAllocator_141018e80 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_141018e80::FUN_141018e80()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141018e80

// @f4 0x141018ec0
namespace f4m_141018ec0 {
// FUN_141018ec0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018ec0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018ec0 {
    void FUN_141018ec0();

    SmallArrayAllocator_141018ec0 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141018ec0::FUN_141018ec0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141018ec0

// @f4 0x141018f00
namespace f4m_141018f00 {
// FUN_141018f00: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018f00 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018f00 {
    void FUN_141018f00();

    SmallArrayAllocator_141018f00 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_141018f00::FUN_141018f00()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141018f00

// @f4 0x141018f40
namespace f4m_141018f40 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141018f40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::FUN_141018f40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141018f40

// @f4 0x141018f80
namespace f4m_141018f80 {
struct CombatCoverSearchDebugData_EdgeData;  // CombatCoverSearchDebugData::EdgeData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>
struct CombatCoverSearchDebugData_EdgeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141018f80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverSearchDebugData_EdgeDataArray::FUN_141018f80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141018f80

// @f4 0x141018fc0
namespace f4m_141018fc0 {
struct CombatCoverEdge;  // CombatCoverEdge
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141018fc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverEdgeArray::FUN_141018fc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141018fc0
