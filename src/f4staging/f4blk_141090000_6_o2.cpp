// src/f4staging/f4blk_141090000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141096280
namespace f4m_141096280 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned short u10;
	char pad12[0x16];
	unsigned __int64 u28;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
};

unsigned char FUN_1410925f0(unsigned __int64, Arg1*, unsigned __int64);

unsigned char FUN_141096280(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	return FUN_1410925f0(v0, apArg1, apThis->u0);

	}
	if (apArg1->u0 == apThis->u8)
	{
	unsigned short v1 = apThis->u10;
	if (apArg1->u8 == (unsigned short)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141096280

// @f4 0x1410962c0
namespace f4m_1410962c0 {
uint8_t FUN_1410962c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x6c);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x14);
        *reinterpret_cast<uint32_t*>(arg2) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x18);
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x1c);
        *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value8;
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg2) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value6;
    return 1;
}
}   // namespace f4m_1410962c0

// @f4 0x141096310
namespace f4m_141096310 {
struct Obj {
    char m_pad_0[0x28];
    void* m_v;
};

extern "C" void FUN_14108bbf0(unsigned __int64, void*);
void FUN_141096310(Obj* self, unsigned __int64 a) { FUN_14108bbf0(a, self->m_v); }
}   // namespace f4m_141096310

// @f4 0x141096330
namespace f4m_141096330 {
uint64_t FUN_14108b190(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141096330_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141096330(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult121 = FUN_14108b190(arg2);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value171 == callResult121) {
        return callResult121;
    } else {
        if (!(callResult121 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult121)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult121;
        if (value171 == 0) {
            return callResult121;
        } else {
            const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value171)->value));
            if (atomicValue441 != 0) {
                return callResult121;
            } else {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value171);
                return reinterpret_cast<DispatchInterface141096330_3a*>(value171)->Invoke();
            }
        }
    }
}
}   // namespace f4m_141096330

// @f4 0x1410964f0
namespace f4m_1410964f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410964f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410964f0

// @f4 0x141096570
namespace f4m_141096570 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141096570(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141096570

// @f4 0x141096600
namespace f4m_141096600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141096600(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141096600

// @f4 0x141096620
namespace f4m_141096620 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141096620(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141096620

// @f4 0x141096670
namespace f4m_141096670 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141096670 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141096670 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141096670* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141096670* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141096670(void* context, Entry141096670** item)
{
    EntryManager141096670* manager = DAT_1438ccfd0;
    Entry141096670* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141096670

// @f4 0x1410966c0
namespace f4m_1410966c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410966c0(ManagedObject* const& object)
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
}   // namespace f4m_1410966c0

// @f4 0x141096730
namespace f4m_141096730 {
struct Object_141096730 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141096730 handleRef;
};

struct PathSource_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141096730 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_141096730* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_141096730 {
    Params_141096730* params;
};

struct __declspec(align(16)) ReferenceHolder_141096730 {
    Reference_141096730* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_141096730** reference);
float FUN_1410b6b10(Reference_141096730* reference, const void* points);

static inline const void* PointsOrNull_141096730(const PathSource_141096730* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141096730(const Filter_141096730* self, Reference_141096730* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_141096730(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096730
int FUN_141096730(Filter_141096730* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141096730 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_141096730* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141096730(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141096730

// @f4 0x141096800
namespace f4m_141096800 {
struct Reference_141096730;
struct Reference_140853bf0;

struct Object_141096800 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141096800 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141096800 handleRef;
};

struct PathSource_141096800 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141096800 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_141096800* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_141096800 {
    Params_141096800* params;
};

struct __declspec(align(16)) ReferenceHolder_141096800 {
    Reference_141096800* pointer;
};
void FUN_140023740(const uint32_t*,Reference_141096730**);
float FUN_1410b6b10(Reference_141096730*,const void*);

static inline const void* PointsOrNull_141096800(const PathSource_141096800* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141096800(const Filter_141096800* self, Reference_141096800* reference)
{
    float distance = FUN_1410b6b10((Reference_141096730*)((Reference_140853bf0*)reference), PointsOrNull_141096800(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096800
int FUN_141096800(Filter_141096800* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141096800 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_141096730**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_141096800* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141096800(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141096800

// @f4 0x141096960
namespace f4m_141096960 {
struct Angle_141096960 {
    float first;                                  
    float second;                                 
};

struct Point_141096960 {
    float x;                                      
    float y;                                      
    float z;                                      
};

struct CombatTargetLocationData_141096960 {
    unsigned int id;                              
    Angle_141096960 angle;                        
    uint32_t unk0c;                               
    uint32_t unk10;                               
    Point_141096960 point;                        
};

struct TypedHeader_141096960 {
    CombatTargetLocationData_141096960* data;     
    uint32_t capacity;                            
};

struct Array_141096960 {
    union {
        BSTArrayHeapAllocator allocator;          
        TypedHeader_141096960 typed;              
    };
    BSTArrayBase base;                            
};

struct AllocatorStorage_141096960 {
    void* unk00;                                  
    BSTArrayHeapAllocator* allocator;             
};

extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_142c496c8[];

void FUN_14109a1f0(Angle_141096960* angle, float first, float second);


// src: PC_PDB_2019 0x141096960
uint32_t FUN_141096960(Array_141096960* array, unsigned int id, float first, float second, const Point_141096960* point)
{
    AllocatorStorage_141096960 allocator;
    void* derivedVtable = &DAT_142c4a948;
    allocator.allocator = &array->allocator;
    allocator.unk00 = derivedVtable;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator),
        (&array->allocator.capacity)[0],
        sizeof(CombatTargetLocationData_141096960));

    void* baseVtable = &DAT_142c496c8;
    allocator.unk00 = baseVtable;

    if (index != (uint32_t)-1) {
        float pointX = point->x;
        float pointY = point->y;
        float pointZ = point->z;
        uint32_t slot = index;
        CombatTargetLocationData_141096960* item = array->typed.data + slot;
        if (item != 0) {
            item->id = id;
            FUN_14109a1f0(&item->angle, first, second);
            (&item->point.x)[0] = pointX;
            (&item->point.y)[0] = pointY;
            (&item->point.z)[0] = pointZ;
        }
    }

    return index;
}
}   // namespace f4m_141096960

// @f4 0x141096a70
namespace f4m_141096a70 {
class BSScrapArrayAllocator;
uint64_t FUN_141097680(uint64_t, uint32_t, uint32_t, float, float);

uint32_t FUN_141096a70(uint64_t arg1, float arg2, float arg3)
{
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult651 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value251), static_cast<uint32_t>(16));
    if (!(callResult651 == 0xffffffffu)) {
        FUN_141097680(arg1, callResult651, 1, arg2, arg3);
    }
    return callResult651;
}
}   // namespace f4m_141096a70

// @f4 0x141096fa0
namespace f4m_141096fa0 {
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
void FUN_141096fa0(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_141096fa0
