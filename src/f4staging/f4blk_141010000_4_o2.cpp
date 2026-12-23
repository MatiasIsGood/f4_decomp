// src/f4staging/f4blk_141010000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141014000
namespace f4m_141014000 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141014000(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141014000

// @f4 0x141014090
namespace f4m_141014090 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141014090(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141014090

// @f4 0x1410140b0
namespace f4m_1410140b0 {
extern void FUN_140004050(void* object, void* arg);
extern void* DAT_1438ccfd8;

bool FUN_1410140b0(void* arg)
{
    FUN_140004050(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1410140b0

// @f4 0x141014100
namespace f4m_141014100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141014100(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141014100

// @f4 0x141014150
namespace f4m_141014150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141014150(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141014150

// @f4 0x1410141e0
namespace f4m_1410141e0 {
struct Object_1410141e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410141e0 handleRef;
};

struct PathSource_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410141e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410141e0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410141e0 {
    Params_1410141e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410141e0 {
    Reference_1410141e0* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1410141e0** reference);
float FUN_1410b6b10(Reference_1410141e0* reference, const void* points);

static inline const void* PointsOrNull_1410141e0(const PathSource_1410141e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410141e0(const Filter_1410141e0* self, Reference_1410141e0* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1410141e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410141e0
int FUN_1410141e0(Filter_1410141e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410141e0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1410141e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410141e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410141e0

// @f4 0x1410142b0
namespace f4m_1410142b0 {
struct Reference_1410141e0;
struct Reference_140853bf0;

struct Object_1410142b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410142b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410142b0 handleRef;
};

struct PathSource_1410142b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410142b0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410142b0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410142b0 {
    Params_1410142b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410142b0 {
    Reference_1410142b0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1410141e0**);
float FUN_1410b6b10(Reference_1410141e0*,const void*);

static inline const void* PointsOrNull_1410142b0(const PathSource_1410142b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410142b0(const Filter_1410142b0* self, Reference_1410142b0* reference)
{
    float distance = FUN_1410b6b10((Reference_1410141e0*)((Reference_140853bf0*)reference), PointsOrNull_1410142b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410142b0
int FUN_1410142b0(Filter_1410142b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410142b0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1410141e0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1410142b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410142b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410142b0

// @f4 0x141014410
namespace f4m_141014410 {
// src: PC_PDB_2019 0x141014410

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aFirst, aSecond);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x208
};

typedef BSTTuple<unsigned char, float> ByteFloatPair;
typedef BSTArray<ByteFloatPair, BSTSmallArrayHeapAllocator<512>> ByteFloatArray;

template unsigned int ByteFloatArray::Add<unsigned char, float>(unsigned char aFirst, float aSecond);
}   // namespace f4m_141014410

// @f4 0x1410144b0
namespace f4m_1410144b0 {
// The inline/heap allocator used by the owning collection's functor. src: RTTI (vtable of the
// functor instantiated with this allocator in the original function).
template <int N>
class BSTSmallArrayHeapAllocator {};

// One 12-byte element appended by the target.
struct ArrayElem {
    uint32_t value;
    uint8_t  flags;
    uint8_t  index;
    uint16_t reserved;
    uint16_t first;
    uint16_t second;
};

// Stand-in for the owning object: a small-array header at offset 0 and a BSTArray at 0x188.
struct Owner {
    uint32_t count;                       // +0x00; bit 31 selects inline storage
    uint32_t flags;                       // +0x04
    union {
        ArrayElem* heapItems;             // +0x08; valid when bit 31 is clear
        ArrayElem inlineItems[1];         // +0x08; valid when bit 31 is set
    };
    char reserved[0x188 - 0x18];          // remainder of the inline allocator storage
    BSTArrayBase array;                   // +0x188

    // Append an element, returning the new slot. src: reasoned name from the AddUninitialized call
    // and the 12-byte element stores.
    uint32_t FUN_1410144b0(uint16_t a, uint16_t b, uint32_t value, uint8_t flags, uint8_t index);
};

uint32_t Owner::FUN_1410144b0(uint16_t a, uint16_t b, uint32_t value, uint8_t flags, uint8_t index) {
    uint32_t cap = count & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<384>*>(this));
    uint32_t slot = array.AddUninitialized(functor, cap, sizeof(ArrayElem));
    if (slot != (uint32_t)-1) {
        ArrayElem* items = (count & 0x80000000u) ? inlineItems : heapItems;
        ArrayElem* elem = &items[slot];
        if (elem) {
            elem->value = value;
            elem->first = a;
            elem->flags = flags;
            elem->second = b;
            elem->index = index;
            elem->reserved = 0;
        }
    }
    return slot;
}
}   // namespace f4m_1410144b0

// @f4 0x141014560
namespace f4m_141014560 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned short u0;
	unsigned short u2;
	float f4;
};



unsigned int FUN_141014560(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg3;
	v1->u0 = (unsigned short)((unsigned int)auiArg1);
	v1->u2 = (unsigned short)((unsigned int)auiArg2);
	}
	}
	return r0;
}
}   // namespace f4m_141014560

// @f4 0x1410145e0
namespace f4m_1410145e0 {
struct Key_1410145e0
{
    uint64_t value;
};

struct Item_1410145e0
{
    Key_1410145e0 key;
    float weight;
    uint32_t pad;
};

struct Array_1410145e0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

uint32_t FUN_1410145e0(Array_1410145e0* array, Key_1410145e0 key, float weight)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Item_1410145e0));
    if (index != 0xffffffff)
    {
        Item_1410145e0* slot = (Item_1410145e0*)array->data + index;
        if (slot)
        {
            slot->key = key;
            slot->weight = weight;
        }
    }
    return index;
}
}   // namespace f4m_1410145e0

// @f4 0x141014650
namespace f4m_141014650 {
struct Effect;
struct EffectArray;

struct EffectHandle
{
    Effect* object;
};

struct EffectEntry
{
    EffectHandle effect;
    float weight;
    uint8_t flags;

    EffectEntry(const EffectHandle& effect, float weight, uint32_t flags)
        : effect(effect), weight(weight), flags(static_cast<uint8_t>(flags))
    {
    }
};

struct EffectArrayAllocator
{
    const void* dispatch;
    EffectArray* array;
};

extern const void* const DAT_142d47ad8[];
uint32_t FUN_141b10d80(uint32_t* size, EffectArrayAllocator* allocator,
    uint32_t capacity, uint32_t elementSize);

struct EffectArray
{
    uint32_t capacityAndStorage;
    union
    {
        EffectEntry* allocated;
        unsigned char local[0x100];
    };
    uint32_t size;

    EffectEntry* Data()
    {
        return (capacityAndStorage & 0x80000000u)
            ? reinterpret_cast<EffectEntry*>(local) : allocated;
    }

    uint32_t FUN_141014650(EffectHandle effect, float weight, uint32_t flags);
};

uint32_t EffectArray::FUN_141014650(EffectHandle effect, float weight, uint32_t flags)
{
    EffectArrayAllocator allocator = { DAT_142d47ad8, this };
    const uint32_t index = FUN_141b10d80(&size, &allocator,
        capacityAndStorage & 0x7fffffffu, sizeof(EffectEntry));
    if (index != UINT32_MAX)
        new (Data() + index) EffectEntry(effect, weight, flags);
    return index;
}
}   // namespace f4m_141014650

// @f4 0x1410146f0
namespace f4m_1410146f0 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSTTupleBhkCollisionQueryResultHandleFloatArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace f4m_1410146f0

// @f4 0x141014730
namespace f4m_141014730 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_141014730(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141014730

// @f4 0x141014940
namespace f4m_141014940 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_141014940(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141014940

// @f4 0x141014b50
namespace f4m_141014b50 {
class BSNavmeshInfo;
struct CoverTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    CoverTriangle(const CoverTriangle &other) : mesh(other.mesh), triangle(other.triangle) {}
};
struct CoverEdgeRef {
    CoverTriangle triangle;
    unsigned edge;
};
struct CoverPoint {
    float x, y, z;
    CoverPoint(const CoverPoint &other) : x(other.x), y(other.y), z(other.z) {}
};
struct CoverSearchEdge {
    CoverEdgeRef reference;
    CoverPoint start, end, normal, direction;
    float length;
    unsigned key;
    struct EdgeIndices {
        unsigned short first, last;
    } indices;
};

// src: reasoned from the cover-search array append and edge constructor
void ConstructCoverSearchEdges(CoverSearchEdge **storage, unsigned first, unsigned count,
                               const CoverSearchEdge &edge) {
    CoverSearchEdge *dest = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++dest)
        new (dest) CoverSearchEdge(edge);
}
}   // namespace f4m_141014b50

// @f4 0x141014fa0
namespace f4m_141014fa0 {
struct Item
{
    uint32_t value;
    uint8_t fourth;
    uint8_t third;
    uint16_t unknown006;
    uint16_t first;
    uint16_t second;
};

struct EntryArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Item* elements;
};

void FUN_141014fa0(EntryArray* object, uint32_t index, uint32_t count, uint16_t first, uint16_t second, uint32_t value, uint8_t fourth, uint8_t third)
{
    Item* entries = (object->flags & 0x80000000) ? (Item*)&object->elements : object->elements;
    Item* current = entries + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            if (current)
            {
                current->value = value;
                current->fourth = fourth;
                current->third = third;
                current->unknown006 = 0;
                current->first = first;
                current->second = second;
            }
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141014fa0
