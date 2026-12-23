// src/f4staging/f4blk_140af0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140af7020
namespace f4m_140af7020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7020* FUN_140af7020();
};

extern void FUN_141b10d00(void*);

Cls140af7020* Cls140af7020::FUN_140af7020()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af7020

// @f4 0x140af7050
namespace f4m_140af7050 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7050 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7050* FUN_140af7050();
};

extern void FUN_141b10d00(void*);

Cls140af7050* Cls140af7050::FUN_140af7050()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af7050

// @f4 0x140af7080
namespace f4m_140af7080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af7080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af7080* FUN_140af7080();
};

extern void FUN_141b10d00(void*);

Cls140af7080* Cls140af7080::FUN_140af7080()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af7080

// @f4 0x140af70b0
namespace f4m_140af70b0 {
class TESForm;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140af70b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140af70b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTTuple<float, TESForm*>.  src: PC_PDB_2019 (class name)
struct Unknown140af70b0Tuple {
    Unknown140af70b0Tuple(const Unknown140af70b0Tuple& other) : first(other.first), second(other.second) {}

    float first;
    TESForm* second;
};

// A BSTArray<BSTTuple<float, TESForm*> >.  src: PC_PDB_2019 0x140af70b0
class Unknown140af70b0Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown140af70b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown140af70b0Tuple));
    }

    const Unknown140af70b0Tuple* begin() const
    {
        const Unknown140af70b0Tuple* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown140af70b0Tuple*>(allocator.data);
        }
        return first;
    }
    const Unknown140af70b0Tuple* end() const
    {
        const Unknown140af70b0Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140af70b0Tuple*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown140af70b0Tuple& item)
    {
        Unknown140af70b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140af70b0Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140af70b0Tuple*>(allocator.data) + index) Unknown140af70b0Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140af70b0
    Unknown140af70b0Array* FUN_140af70b0(const Unknown140af70b0Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140af70b0Array* Unknown140af70b0Array::FUN_140af70b0(const Unknown140af70b0Array& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    const Unknown140af70b0Tuple* item = aCopy.begin();
    const Unknown140af70b0Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140af70b0

// @f4 0x140af71a0
namespace f4m_140af71a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140af71a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140af71a0

// @f4 0x140af71c0
namespace f4m_140af71c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af71c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af71c0* FUN_140af71c0();
};

extern void FUN_141b10d00(void*);

Cls140af71c0* Cls140af71c0::FUN_140af71c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af71c0

// @f4 0x140af71f0
namespace f4m_140af71f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af71f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af71f0* FUN_140af71f0();
};

extern void FUN_141b10d00(void*);

Cls140af71f0* Cls140af71f0::FUN_140af71f0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af71f0

// @f4 0x140af7320
namespace f4m_140af7320 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_140af7320(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_140af7320

// @f4 0x140af7360
namespace f4m_140af7360 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned short u18;
};

void FUN_1402f7b50(Object*, unsigned int, unsigned int);

Object* FUN_140af7360(Object* apThis)
{
	FUN_1402f7b50(apThis, 0, 0);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140af7360

// @f4 0x140af7390
namespace f4m_140af7390 {
struct ValueBlock;

// Copies the first part (to +0x18).
void FUN_140af70b0(ValueBlock* a_this, const ValueBlock* a_other);

// A first part copied by FUN_140af70b0, then thirty-two 4-byte values.
struct ValueBlock
{
	uint64_t unk00;      // 00
	uint64_t unk08;      // 08
	uint64_t unk10;      // 10
	uint32_t m_value18;  // 18
	uint32_t m_value1C;  // 1C
	uint32_t m_value20;  // 20
	uint32_t m_value24;  // 24
	uint32_t m_value28;  // 28
	uint32_t m_value2C;  // 2C
	uint32_t m_value30;  // 30
	uint32_t m_value34;  // 34
	uint32_t m_value38;  // 38
	uint32_t m_value3C;  // 3C
	uint32_t m_value40;  // 40
	uint32_t m_value44;  // 44
	uint32_t m_value48;  // 48
	uint32_t m_value4C;  // 4C
	uint32_t m_value50;  // 50
	uint32_t m_value54;  // 54
	uint32_t m_value58;  // 58
	uint32_t m_value5C;  // 5C
	uint32_t m_value60;  // 60
	uint32_t m_value64;  // 64
	uint32_t m_value68;  // 68
	uint32_t m_value6C;  // 6C
	uint32_t m_value70;  // 70
	uint32_t m_value74;  // 74
	uint32_t m_value78;  // 78
	uint32_t m_value7C;  // 7C
	uint32_t m_value80;  // 80
	uint32_t m_value84;  // 84
	uint32_t m_value88;  // 88
	uint32_t m_value8C;  // 8C
	uint32_t m_value90;  // 90
	uint32_t m_value94;  // 94

	ValueBlock* FUN_140af7390(const ValueBlock* a_other);
};

// Copy assignment written out: the first part, then each value; returns this.
ValueBlock* ValueBlock::FUN_140af7390(const ValueBlock* a_other)
{
	FUN_140af70b0(this, a_other);
	m_value18 = a_other->m_value18;
	m_value1C = a_other->m_value1C;
	m_value20 = a_other->m_value20;
	m_value24 = a_other->m_value24;
	m_value28 = a_other->m_value28;
	m_value2C = a_other->m_value2C;
	m_value30 = a_other->m_value30;
	m_value34 = a_other->m_value34;
	m_value38 = a_other->m_value38;
	m_value3C = a_other->m_value3C;
	m_value40 = a_other->m_value40;
	m_value44 = a_other->m_value44;
	m_value48 = a_other->m_value48;
	m_value4C = a_other->m_value4C;
	m_value50 = a_other->m_value50;
	m_value54 = a_other->m_value54;
	m_value58 = a_other->m_value58;
	m_value5C = a_other->m_value5C;
	m_value60 = a_other->m_value60;
	m_value64 = a_other->m_value64;
	m_value68 = a_other->m_value68;
	m_value6C = a_other->m_value6C;
	m_value70 = a_other->m_value70;
	m_value74 = a_other->m_value74;
	m_value78 = a_other->m_value78;
	m_value7C = a_other->m_value7C;
	m_value80 = a_other->m_value80;
	m_value84 = a_other->m_value84;
	m_value88 = a_other->m_value88;
	m_value8C = a_other->m_value8C;
	m_value90 = a_other->m_value90;
	m_value94 = a_other->m_value94;
	return this;
}
}   // namespace f4m_140af7390

// @f4 0x140af74a0
namespace f4m_140af74a0 {
extern void* DAT_142d1a368[];
void FUN_140d3e560(void* apThis);

void** FUN_140af74a0(void** apThis)
{
	*apThis = DAT_142d1a368;
	FUN_140d3e560(apThis);
	return apThis;
}
}   // namespace f4m_140af74a0

// @f4 0x140af74d0
namespace f4m_140af74d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140af74d0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintFloatArrayScrap::FUN_140af74d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140af74d0

// @f4 0x140af7500
namespace f4m_140af7500 {
struct BSTTupleBGSInventoryItemUint;  // BSTTuple<BGSInventoryItem*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSInventoryItem*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSInventoryItemUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140af7500();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSInventoryItemUintArrayScrap::FUN_140af7500()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140af7500

// @f4 0x140af7540
namespace f4m_140af7540 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140af7540();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140af7540()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140af7540

// @f4 0x140af7570
namespace f4m_140af7570 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140af7570();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140af7570()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140af7570

// @f4 0x140af75a0
namespace f4m_140af75a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_140af75a0(int64_t argument1)
{
  int64_t value1;
  int64_t *value2;
  uint64_t value3;

  value2 = *(int64_t **)(argument1 + 8);
  if (value2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *value2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
          *value2 = 0;
        }
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_140af75a0

// @f4 0x140af76c0
namespace f4m_140af76c0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void FUN_140af76c0(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af76c0

// @f4 0x140af7700
namespace f4m_140af7700 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void FUN_140af7700(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af7700

// @f4 0x140af7770
namespace f4m_140af7770 {
extern void* DAT_142d1a368[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_140af7770(void** apThis)
{
	*apThis = DAT_142d1a368;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_140af7770

// @f4 0x140af78f0
namespace f4m_140af78f0 {
struct RefObj_140af78f0
{
    virtual ~RefObj_140af78f0() throw();
    long refCount;      // 0x8
};

struct Holder_140af78f0
{
    void* first;                // 0x0
    RefObj_140af78f0* obj;      // 0x8
};

struct Target_140af78f0;

void* FUN_1401a61f0(Target_140af78f0** src, int arg) throw();
Holder_140af78f0* FUN_1402f7b50(Holder_140af78f0* out, void* a, void* b) throw();
void FUN_1402f7bf0(void* self, Holder_140af78f0* value) throw();
void FUN_1402f7c20(void* self, Holder_140af78f0* value) throw();

struct LazyHolder_140af78f0
{
    Holder_140af78f0 value;     // 0x0
    bool valid;                 // 0x10
    Target_140af78f0*** src;    // 0x18
    uint32_t* index;            // 0x20

    LazyHolder_140af78f0* FUN_140af78f0();
};

static inline void Release_140af78f0(RefObj_140af78f0* o)
{
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
}

LazyHolder_140af78f0* LazyHolder_140af78f0::FUN_140af78f0()
{
    if (!valid)
    {
        Holder_140af78f0 tmp;
        Holder_140af78f0 made;
        Target_140af78f0* t = **src;
        Holder_140af78f0* h = FUN_1402f7b50(&tmp, t, FUN_1401a61f0(*src, *index));
        FUN_1402f7b50(&made, h->first, h->obj);
        Release_140af78f0(tmp.obj);
        if (valid)
            FUN_1402f7c20(this, &made);
        else
        {
            FUN_1402f7bf0(this, &made);
            valid = true;
        }
        Release_140af78f0(made.obj);
    }
    return this;
}
}   // namespace f4m_140af78f0

// @f4 0x140af79b0
namespace f4m_140af79b0 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* FUN_140af79b0(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140af79b0

// @f4 0x140af7a20
namespace f4m_140af7a20 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d1a368[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_140af7a20 {
    void* vptr;

    FUN_140af7a20(int flag);
};

FUN_140af7a20::FUN_140af7a20(int flag)
{
    vptr = DAT_142d1a368;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140af7a20

// @f4 0x140af7a90
namespace f4m_140af7a90 {
// BSTTuple<float,TESForm*>
struct BSTTupleFloatTESForm {
    BSTTupleFloatTESForm(const BSTTupleFloatTESForm& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatTESForm& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatTESFormArray::Add(const BSTTupleFloatTESForm& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatTESForm));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatTESForm*>(data)[index]) BSTTupleFloatTESForm(item);
    }
    return index;
}
}   // namespace f4m_140af7a90

// @f4 0x140af7af0
namespace f4m_140af7af0 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140af7af0(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140af7af0

// @f4 0x140af7b30
namespace f4m_140af7b30 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140af7b30(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140af7b30

// @f4 0x140af7b70
namespace f4m_140af7b70 {
class ObjectInterface;

struct ScriptValue {
    ObjectInterface* objectInterface;
    uint32_t flags;
    void* data;

    bool IsManagedValue() const { return ((flags >> 6) & 1) != 0; }
};

void FUN_1420b9c80(ObjectInterface* objectInterface, ScriptValue* value, void* data);

// Changes the value's type, releasing a managed value first.
void FUN_140af7b70(ScriptValue* value, uint32_t type) {
    if (value->IsManagedValue()) {
        FUN_1420b9c80(value->objectInterface, value, value->data);
        value->objectInterface = 0;
    }
    value->flags = type;
}
}   // namespace f4m_140af7b70

// @f4 0x140af7bc0
namespace f4m_140af7bc0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140af7bc0(bool enable);
};

void NiCamera::FUN_140af7bc0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140af7bc0

// @f4 0x140af7bf0
namespace f4m_140af7bf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140af7bf0(bool enable);
};

void NiCamera::FUN_140af7bf0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140af7bf0

// @f4 0x140af7c20
namespace f4m_140af7c20 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_140af7c20(int64_t argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = *(int64_t **)(argument1 + 8);
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_140af7c20

// @f4 0x140af7ce0
namespace f4m_140af7ce0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void FUN_140af7ce0(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140af7ce0

// @f4 0x140af7d30
namespace f4m_140af7d30 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x10.
struct OptionalPlacedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void FUN_1402f7bf0(OptionalPlacedF10* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140af7d30(OptionalPlacedF10* optional)
{
    if (optional) {
        FUN_1402f7bf0(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140af7d30

// @f4 0x140af7d80
namespace f4m_140af7d80 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
            pString = 0;
        }
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140af7d80
void BSTArray<String, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    String* item = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~String();
}
}   // namespace f4m_140af7d80

// @f4 0x140af7e00
namespace f4m_140af7e00 {
// src: reasoned name. A counted object (count at +8, deleted through its virtual destructor at zero).
class OptionalCountedObject {
public:
    virtual ~OptionalCountedObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An optional counted reference: the reference at +0x8 and the present flag at +0x10.
struct OptionalCountedRef_8_10 {
    char unk00[0x8];
    OptionalCountedObject* object;  // 8
    bool present;                   // 10
};

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the
// reference and marks the optional empty.
void FUN_140af7e00(OptionalCountedRef_8_10* optional)
{
    OptionalCountedObject* held = optional->object;
    if (held) {
        held->DecRef();
    }
    optional->present = false;
}
}   // namespace f4m_140af7e00

// @f4 0x140af7e70
namespace f4m_140af7e70 {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void FUN_1420a8060(void* object, void* target, void* source, void* context, bool condition);

void FUN_140af7e70(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    FUN_1420a8060(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_140af7e70

// @f4 0x140af7f20
namespace f4m_140af7f20 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void FUN_140af7f20(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_140af7f20

// @f4 0x140af7fc0
namespace f4m_140af7fc0 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry

// BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
struct InventoryUserUIInterfaceEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void InventoryUserUIInterfaceEntryArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace f4m_140af7fc0
